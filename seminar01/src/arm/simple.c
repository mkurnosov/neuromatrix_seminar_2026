#include <stdlib.h>
#include <stdio.h>
#include "nm6408load_arm.h"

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
        printf("ARM%d args - num = %d, ptr = 0x%x\n", acl_getClusterID(), argc, argv);
        if (argc > 1)
            n = atoi(argv[1]);
    }

    for (int i = 0; i < argc; i++)
        printf("ARM%d argv[%d] (addr 0x%x) = %s\n", acl_getClusterID(), i, *(argv + i), argv[i]);

    printf("ARM%d, board %s: fact(%d)\n", acl_getClusterID(), acl_getBoardName(), n);
    return fact(n);
}
