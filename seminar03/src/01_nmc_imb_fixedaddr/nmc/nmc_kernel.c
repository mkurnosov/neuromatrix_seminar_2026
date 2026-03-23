#include <stdio.h>
#include "nm6408load_nmc.h"

/*
 * Код .text и секции данных .bss, .data, .heap, размещены в памяти DDR3 (EMI), см. lds-скрипт
 * Банки внутренней памяти каждого NMC ядра свободны
 */
#define NMMB1_ADDR 0x00004000

int nmc_kernel()
{
    int cluster_id = ncl_getClusterID();
    int core_id = ncl_getCoreID();
    int core_index = cluster_id * 4 + core_id;

    printf("# nmc kernel: cluster%2d, core %2d\n", cluster_id, core_id);

    /* Барьерная синхронизация с host-процессом, ждем готовности входных данных, передаем ему сообщение 0x200 */
    int rc = ncl_hostSync(0x201);
    if (rc != 0x1) {
        printf("# nmc kernel error: %2d.%2d, index %2d: invalid sync message %d\n", cluster_id, core_id, core_index, rc);
        return -1;
    }

    volatile int *input = (volatile int *)(NMMB1_ADDR);
    printf("# nmc kernel: %2d.%2d, index %2d: input %2d, %2d\n", cluster_id, core_id, core_index, input[0], input[1]);

    /* Вычисления */
    int len = 7 * 16 * 1024;        // данные в банках NMMB1, NMMB2, ..., NMMB7
    for (int i = 0; i < len; i++) {
        input[i] *= 2;
    }

    /* Барьерная синхронизация с host-процессом, уведомляем о завершении вычислений и готовности данных */
    rc = ncl_hostSync(0x202);
    if (rc != 0x2) {
        printf("# nmc kernel error: %2d.%2d, index %2d: invalid sync message %d\n", cluster_id, core_id, core_index, rc);
        return -1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    int rc = nmc_kernel();
    return rc;
}
