#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <sched.h>

#include <sys/types.h>
#include <sys/time.h>

#if defined(MC12705)
#include "mc12705load.h"
#elif defined(NM_CARD)
#include "nm_card_load.h"
#elif defined(NM_MEZZO)
#include "nm_mezzo_load.h"
#elif defined(NM_QUAD)
#include "nm_quad_load.h"
#elif defined(NEURO_MEZZANINE)
#include "neuro_mezzanine_load.h"
#else
#error "Unknown board!"
#endif

#include "io_host.h"

enum {
    NMC_CORES = 4 * 4,
    NMC_CORES_PER_CLUSTER = 4
};

pthread_mutex_t work_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t wait_cond = PTHREAD_COND_INITIALIZER;

int pipe_fd[2];
int thread_ret[NMC_CORES];
PL_Board *board;

int in_progress = 0;
int do_wait = 1;

const char *NMC_exec_filename[NMC_CORES_PER_CLUSTER] = {
    "./nmc/nmc0_part.abs",
    "./nmc/nmc1_part.abs",
    "./nmc/nmc2_part.abs",
    "./nmc/nmc3_part.abs"
};

void *thread_func(void *arg);
double wtime();

int main()
{
    /* Создаем pipe для уведомления главного потока о завершении работы дочернего потока */
    int ret = pipe(pipe_fd);
    if (ret < 0)
        return EXIT_FAILURE;

    unsigned int boardCount;
    if (PL_GetBoardCount(&boardCount) != PL_OK) {
        printf("ERROR: Failed get count of NM boards!\n");
        return EXIT_FAILURE;
    }
    if (boardCount < 1) {
        printf("ERROR: Failed find board!\n");
        return EXIT_FAILURE;
    }
    if (PL_GetBoardDesc(0, &board) != PL_OK) {
        printf("ERROR: Failed open board 0!\n");
        return EXIT_FAILURE;
    }

    /* Перезагрузка всех процессорных ядер CнК модуля */
    if (PL_ResetBoard(board) != PL_OK) {
        printf("ERROR: Failed reset board!\n");
        PL_CloseBoardDesc(board);
        return EXIT_FAILURE;
    }
    /* Загрузка в память модуля и запуск кода начальной инициализации */
    if (PL_LoadInitCode(board) != PL_OK) {
        printf("ERROR: Failed load init code!\n");
        PL_CloseBoardDesc(board);
        return EXIT_FAILURE;
    }

    /* Запуск потока для управления каждым из 16 NMC ядер SoC NM6408 */
    pthread_t threads[NMC_CORES];
    for (int i = 0; i < NMC_CORES; i++) {
        PL_CoreNo coreno;
        coreno.cluster_id = i / NMC_CORES_PER_CLUSTER; /* 0..3 */
        coreno.nm_id = i % NMC_CORES_PER_CLUSTER;  /* 0..3 */
        thread_ret[i] = -1;
        if (pthread_create(&threads[i], NULL, thread_func, (void *)((unsigned long)i))) {
            for (; i > 0; i--)
                pthread_cancel(threads[i - 1]);
            exit(EXIT_FAILURE);
        }
    }
    /* Уведомляем дочерние потоки, что все запущены */
    pthread_mutex_lock(&work_mutex);
    do_wait = 0;
    pthread_cond_broadcast(&wait_cond);
    pthread_mutex_unlock(&work_mutex);

    /* NMC ядра выполняют вычисления ... */

    /* Ждем завершения дочерних потоков */
    for (;;) {
        pthread_t thread;
        int *thread_ret;
        ret = read(pipe_fd[0], &thread, sizeof(pthread_t));
        if (ret != sizeof(pthread_t))
            exit(EXIT_FAILURE);
        pthread_join(thread, (void **)&thread_ret);

        pthread_mutex_lock(&work_mutex);
        in_progress--;
        if (!in_progress) {
            pthread_mutex_unlock(&work_mutex);
            break;
        }
        pthread_mutex_unlock(&work_mutex);
    }
    PL_CloseBoardDesc(board);
    return 0;
}

void *thread_func(void *arg)
{
    /* Ожидание запуска всех потоков, ждем уведомления от главного потока */
    pthread_mutex_lock(&work_mutex);
    in_progress++;
    while (do_wait)
        pthread_cond_wait(&wait_cond, &work_mutex);
    pthread_mutex_unlock(&work_mutex);

    double ttotal = -wtime();

    /* Получаем доступ к NMC ядру */
    int core_index = (unsigned long)arg;
    PL_CoreNo coreno;
    coreno.cluster_id = core_index / NMC_CORES_PER_CLUSTER; /* 0..3 */
    coreno.nm_id = core_index % NMC_CORES_PER_CLUSTER;  /* 0..3 */
    PL_Access *access = NULL;
    if (PL_GetAccess(board, &coreno, &access) != PL_OK) {
        print_mutex_lock();
        printf("ERROR[%d]: Failed get access!\n", core_index);
        print_mutex_unlock();
        goto err_exit;
    }

    /* Запускаем исполняемый файл на NMC ядре */
    print_mutex_lock();
    printf("# host thread %2d: run program `%s` on NMC: cluster %2d, core %2d\n",
           core_index, NMC_exec_filename[coreno.nm_id], coreno.cluster_id, coreno.nm_id);
    print_mutex_unlock();

    double tload = -wtime();
    int ret = PL_LoadProgramFile(access, NMC_exec_filename[coreno.nm_id]);
    if (ret != PL_OK) {
        print_mutex_lock();
        printf("ERROR[%d]: Failed load program\n", core_index);
        print_mutex_unlock();
        goto err_exit;
    }
    tload += wtime();

    /* Копируем данные в память NMC ядра */

    /*
    int PL_WriteMemBlock (PL_Access *access, PL_Word *block, PL_Addr address, PL_Word len);
    Копирует блок данных размером len слов процессорного ядра из памяти host-процесса (по адресу block) в разделяемую память модуля по адресу address.
    Значение address должно быть адресом (не смещением), принадлежащим памяти модуля, с точки зрения процессорного ядра, доступного по дескриптору access.
    Адресация для NM должна быть в 32-разр. словах.
    */

    PL_Addr addr = 0x00004000;    // Адрес банка внутренней памяти NMMB1 (16K * 32 бита = 64KiB)
    PL_Word len = 7 * 16 * 1024;  // Занимаем 7 банков по 16K слов по 32 бита = 448 KiB
    PL_Word *block = malloc(sizeof(*block) * len);
    for (int i = 0; i < len; i++)
        block[i] = core_index + 1;
    printf("# host thread %2d: copy %2d %2d\n", core_index, block[0], block[1]);

    double twrite = -wtime();
    int rc = PL_WriteMemBlock(access, block, addr, len);
    twrite += wtime();
    if (rc != PL_OK) {
        print_mutex_lock();
        printf("ERROR[%d]: Failed write mem block to NMC\n", core_index);
        print_mutex_unlock();
        goto err_exit;
    }
    free(block);

    /* Уведомляем NMC ядро о готовности данных */
    double tsync = -wtime();
    int retVal = 0;
    rc = PL_Sync(access, 0x1, &retVal);
    tsync += wtime();
    /*
     Host- и NM- процессы дожидаются друг друга у "барьера" PL_Sync | ncl_hostSync и возобновляют исполнение только после того,
     как обменяются сообщениями -- retVal будет содержать скаляр переданный в ncl_hostSync
    */
    if (rc != PL_OK || retVal != 0x201) {
        print_mutex_lock();
        printf("ERROR[%d]: Failed sync host and nmc, retVal %d\n", core_index, retVal);
        print_mutex_unlock();
        goto err_exit;
    }

    /* Ждем уведомления от NMC ядра о завершении вычислений и готовности данных */
    tsync -= wtime();
    rc = PL_Sync(access, 0x2, &retVal);
    tsync += wtime();

    if (rc != PL_OK || retVal != 0x202) {
        print_mutex_lock();
        printf("ERROR[%d]: Failed sync hsot and nmc, retVal %d\n", core_index, retVal);
        print_mutex_unlock();
        goto err_exit;
    }

    /* Копируем данные из памяти NMC ядра */
    PL_Word *outblock = malloc(sizeof(*outblock) * len);
    double tread = -wtime();
    rc = PL_ReadMemBlock(access, outblock, addr, len);
    tread += wtime();
    if (rc != PL_OK) {
        print_mutex_lock();
        printf("ERROR[%d]: Failed read mem block from NMC\n", core_index);
        print_mutex_unlock();
        goto err_exit;
    }
    printf("# host thread %2d: result from NMC %2d %2d\n", core_index, outblock[0], outblock[1]);
    free(outblock);

    /* Ждем заверения программы на NMC ядре */
    IO_Service *service = IO_ServiceStart(access, NULL, NULL,NULL);
    int rep_count = 100000;

    while (1) {
        PL_Word status;
        PL_Word result;

        if (PL_GetStatus(access, &status) == PL_OK) {
            if (status == PROGRAM_PROGRESS) {
                rep_count--;
                if (!rep_count) {
                    print_mutex_lock();
                    printf("ERROR[%d]: Failed wait program done!\n", core_index);
                    print_mutex_unlock();
                    goto err_exit;
                }
                continue;
            }
            if (status != PROGRAM_FINISHED) {
                print_mutex_lock();
                if (status == PROGRAM_EXEPTION)
                    printf("ERROR[%d]: Abort program execution!\n", core_index);
                else
                    printf("ERROR[%d]: Failed program status!\n", core_index);
                print_mutex_unlock();
                goto err_exit;
            } else if (PL_GetResult(access, &result) == PL_OK) {
                print_mutex_lock();
                //printf("# host thread %2d: nmc result: %d\n", core_index, result);
                print_mutex_unlock();
                break;
            } else {
                print_mutex_lock();
                printf("ERROR[%d]: Failed get result!\n", core_index);
                print_mutex_unlock();
                goto err_exit;
            }
        } else {
            print_mutex_lock();
            printf("ERROR[%d]: Failed get status!\n", core_index);
            print_mutex_unlock();
            goto err_exit;
        }
    }
    thread_ret[core_index] = 0;

    ttotal += wtime();
    double bw_write = len / (1024.0 * 1024.0) / twrite;
    double bw_read = len / (1024.0 * 1024.0) / tread;

    printf("# host thread %2d: ttotal %.6f, tload %.6f, twrite %.6f (%.1f MiB/s), tsync %.6f, tread %.6f (%.1f MiB/s)\n",
           core_index, ttotal, tload, twrite, bw_write, tsync, tread, bw_read);

err_exit:
    if (service)
        IO_ServiceStop(&service, NULL);
    if (access)
        PL_CloseAccess(access);

    /* Уведомляем главный поток о завершении выполнения */
    pthread_t self_thread = pthread_self();
    ret = write(pipe_fd[1], &self_thread, sizeof(pthread_t));
    if (ret != sizeof(pthread_t))
        exit(EXIT_FAILURE);
    sleep(1);
    pthread_exit(&thread_ret[core_index]);
}

double wtime()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}
