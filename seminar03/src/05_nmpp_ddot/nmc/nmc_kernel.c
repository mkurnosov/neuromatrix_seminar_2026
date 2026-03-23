#include <stdio.h>
#include <stdlib.h>
#include "nm6408load_nmc.h"

#include "nmpp/nmblas.h"
#include "nmpp/nmtype.h"

enum { SIZE_MAX = 1 * 1024 * 1024};
double x[SIZE_MAX];
double y[SIZE_MAX];

int nmc_kernel()
{
    int cluster_id = ncl_getClusterID();
    int core_id = ncl_getCoreID();
    int core_index = cluster_id * 4 + core_id;

    /* Получаем размер блока от хоста */
    size_t buf_size;
    ncl_hostSyncArray(1, NULL, 0, NULL, &buf_size);
    printf("# nmc kernel: cluster%2d, core %2d, received buf size %d\n", cluster_id, core_id, (int)buf_size);

    /* Передаем адрес буфера хосту */
    ncl_hostSyncArray(2, x, 0, NULL, NULL);
    ncl_hostSyncArray(3, y, 0, NULL, NULL);

    /* Барьерная синхронизация с host-процессом, ждем готовности входных данных */
    ncl_hostSync(4);

    /* Вычисления */
    double res = nmblas_ddot(buf_size, x, 1, y, 1);
    printf("# nmc kernel: %2d.%2d, index %2d: ddot: %.4f\n", cluster_id, core_id, core_index, res);

    /* Барьерная синхронизация с host-процессом, уведомляем о завершении вычислений и готовности данных */
    ncl_hostSync(5);
    return 0;
}

int main(int argc, char *argv[])
{
    int rc = nmc_kernel();
    return rc;
}
