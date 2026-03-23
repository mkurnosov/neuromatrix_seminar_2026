#include <stdlib.h>
#include <stdio.h>
#include "nm6408load_nmc.h"

int fact(int n)
{
    if (n == 1)
        return 1;
    int res = fact(n - 1) * n;
    return res;
}

int main(int argc, char *argv[])
{
    int n = 10;
    if (argc) {
        printf("NMC%d:%d args - num = %d, ptr = 0x%x\n", ncl_getClusterID(), ncl_getCoreID(), argc, argv);
        if (argc > 1)
            n = atoi(argv[1]);
    }

    for (int i = 0; i < argc; i++)
        printf("NMC%d:%d argv[%d] (addr 0x%x) = %s\n", ncl_getClusterID(),  ncl_getCoreID(), i, *(argv + i), argv[i]);

    printf("fact() addr: %p\n", (void *)fact);
    printf("Board %s NMC%d:%d, fact(%d)\n", ncl_getBoardName(), ncl_getClusterID(),  ncl_getCoreID(), n);
    return fact(n);
}
