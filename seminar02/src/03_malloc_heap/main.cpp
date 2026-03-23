#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define SIZE (8192 / 4)

/*
Функция malloc динамически выделяет память в секции .heap.
Для возможности выделения памяти в разных банках, предусмотрена работа с несколькими кучами: .heap , .heap1,.heap2, ..., .heap15
Функция выбора активной кучи nmc_malloc_set_heap(int heap_num), heap_num - номер кучи для выделения памяти.

heap_num=0 - куча .heap,
heap_num=1        .heap1
heap_num=2        .heap2
...
Функция malloc принимает размер массива в 32-разрядных словах, а не байтах!

По умолчанию (если не было вызова nmc_malloc_set_heap) функция malloc() сначала ищет требуемый объем памяти в куче .heap,
потом в .heap1, .heap2. и т.д.
*/

__attribute__ ((section (".text.imu0")))
int main()
{
    volatile clock_t t0, t1, terr, dt[8];
    t0 = clock();
    t0 = clock();
    t1 = clock();
    terr = t1 - t0; // clock overhead

    int *buffer0 = (int *)malloc(SIZE); // alloc 1kB in .heap

    nmc_malloc_set_heap(1);
    int *buffer1 = (int *)malloc(SIZE); // alloc 1kB in .heap1

    nmc_malloc_set_heap(2);
    int *buffer2 = (int *)malloc(SIZE); // alloc 1kB in .heap2

    nmc_malloc_set_heap(3);
    int *buffer3 = (int *)malloc(SIZE); // alloc 1kB in .heap3

    printf("addr buffer0 in .heap  = %p\n", buffer0);
    printf("addr buffer1 in .heap1 = %p\n", buffer1);
    printf("addr buffer2 in .heap2 = %p\n", buffer2);
    printf("addr buffer3 in .heap3 = %p\n", buffer3);

    nmc_malloc_set_heap(0);
    for (int i = 0; i < 4; i++) {
        int *buffer = (int *)malloc(32 * SIZE);
        printf("loop: buffer in .heap(0)  = %p\n", buffer);
    }

    nmc_malloc_set_heap(-1); // all heaps available
    for (int i = 0; i < 4; i++){
        int *buffer = (int *)malloc(32 * SIZE); // alloc 16kB
        printf("loop: buffer in some heap(-1) = %p\n", buffer);
    }

    nmc_malloc_set_heap(8);
    int *buffer8 = (int *)malloc(SIZE * SIZE); // alloc 4MB in .heap8 (EMI_CPU)
    printf("addr buffer8 in .heap8(EMI_CPU)  = %p\n", buffer8);

    t0 = clock();
    memcpy(buffer1, buffer0, SIZE);
    t1 = clock();
    dt[0] = t1 - t0 - terr;

    t0 = clock();
    memcpy(buffer8, buffer1, SIZE);
    t1 = clock();
    dt[1] = t1 - t0 - terr;

    printf("clock overhead: %ld clocks\n", terr);
    printf("memcpy heap0->heap1         : %ld ticks, %f ticks/32-bit-word\n", dt[0], float(dt[0]) / SIZE);
    printf("memcpy heap1->heap8(EMI_CPU): %ld ticks, %f ticks/32-bit-word\n", dt[1], float(dt[1]) / SIZE);

    free(buffer8);
    free(buffer0);
    free(buffer1);
    free(buffer2);
    free(buffer3);
    return 0;
}
