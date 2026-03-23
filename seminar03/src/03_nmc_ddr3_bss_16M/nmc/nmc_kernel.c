#include <stdio.h>
#include <stdlib.h>
#include "nm6408load_nmc.h"

enum { BUF_SIZE_MAX = 8 * 1024 * 1024};

/* Неиницализированный массив, распределяется в секцию .bss */
int buf[BUF_SIZE_MAX];

int nmc_kernel()
{
    int cluster_id = ncl_getClusterID();
    int core_id = ncl_getCoreID();
    int core_index = cluster_id * 4 + core_id;
    printf("# nmc kernel: cluster%2d, core %2d\n", cluster_id, core_id);

    /* Получаем размер блока от хоста */
    size_t buf_size;
    int hostValue = ncl_hostSyncArray(1, NULL, 0, NULL, &buf_size);
    if (hostValue != 1) {
        printf("# nmc kernel error: %2d.%2d, index %2d: sync failed\n", cluster_id, core_id, core_index);
        return -1;
    }
    printf("# nmc kernel: cluster%2d, core %2d, received buf size %d\n", cluster_id, core_id, (int)buf_size);
    fflush(stdout);

    printf("# nmc kernel: %2d.%2d, index %2d: buf %p\n", cluster_id, core_id, core_index, buf);

    /* Передаем адрес буфера хосту */
    hostValue = ncl_hostSyncArray(2, buf, 0, NULL, NULL);
    if (hostValue != 2) {
        printf("# nmc kernel error: %2d.%2d, index %2d: sync failed\n", cluster_id, core_id, core_index);
        return -1;
    }

    /* Барьерная синхронизация с host-процессом, ждем готовности входных данных, передаем ему сообщение 3 */
    hostValue = ncl_hostSync(3);
    if (hostValue != 3) {
        printf("# nmc kernel error: %2d.%2d, index %2d: invalid sync message %d\n", cluster_id, core_id, core_index, hostValue);
        return -1;
    }

    printf("# nmc kernel: %2d.%2d, index %2d: input %2d, %2d\n", cluster_id, core_id, core_index, buf[0], buf[1]);

    /* Вычисления */
    for (int i = 0; i < buf_size; i++) {
        buf[i] *= 2;
    }

    /* Барьерная синхронизация с host-процессом, уведомляем о завершении вычислений и готовности данных */
    hostValue = ncl_hostSync(4);
    if (hostValue != 4) {
        printf("# nmc kernel error: %2d.%2d, index %2d: invalid sync message %d\n", cluster_id, core_id, core_index, hostValue);
        return -1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    int rc = nmc_kernel();
    return rc;
}
