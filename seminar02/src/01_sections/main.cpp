#include <math.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

#define SIZE 1024

int buffer_in_data[4] = {0xa, 0xb, 0xc, 0xd};     // Секция .data

int buffer_in_bss[4];                             // Секция .bss неинициализированных данных

// Распределение неинициализированного buffa_im0[] в секцию ".data.imu0", при старте инициализируется 0
__attribute__ ((section (".data.imu0"))) int buff_im0[SIZE];

// Частично инициализированный массив buff123, распределение в секцию ".data.imu0", 0 в неинициализированной части
__attribute__ ((section (".data.imu0")))  int buff123[4] = {123, 123};

// Неинициализированный массив buffn попадет в секцию ".noinit.data", не будет обнулен
__attribute__ ((section (".noinit.data")))  int buffn[4];

// Инициализированный массив попадет в секцию данных ".bss.data"
// и будет обнулен при старте программы, за счет ключевого слова .bss,
// не смотря на то, что массив buff456 изначально проинициализирован
__attribute__ ((section (".bss.data")))  int buff456[4] = {456, 777, 777, 777};

__attribute__ ((section (".data.imu1")))  int buff_im1[SIZE];
__attribute__ ((section (".data.imu2")))  int buff_im2[SIZE];
__attribute__ ((section (".data.emi" )))  int buff_emi[SIZE];

// Массив buffer_foo попадет в секцию по умолчанию ".data"
int buffer_foo[4] = {1,2,3,4};

// Функция попадет в секцию кода по умолчанию ".text"
int fact(int n)
{
    if (n == 1)
        return 1;
    int res = fact(n - 1) * n;
    return res;
}

// Функция попадет в секцию кода ".text.imu1"
__attribute__ ((section (".text.imu1"), noinline))
int fact_imu(int n)
{
    if (n == 1)
        return 1;
    int res = fact_imu(n - 1) * n;
    return res;
}

// Функция попадет в секцию кода ".text.emi"
__attribute__ ((section (".text.emi"), noinline))
int fact_emi(int n)
{
    if (n == 1)
        return 1;
    int res = fact_emi(n - 1) * n;
    return res;
}

// функция попадет в секцию кода по умолчанию ".text"
void foo () { }

#ifdef __NM6408__
#define CHSR_SET 0x00020C02
#define CSR_CLR  0x00020C04
#endif

// Включает/отключает кеш команд
// IFU содержит кэш-память команд объёмом 1024*64 бит, считываемые из внутренней или из внешней памяти системы (8 way set-associative cache)
// код из внутренней памяти никогда не кэшируется
void cache_enable(bool cen)
{
    // Запись в область памяти REG_NMPU
    #ifdef __NMC4__
    if (cen)
        (*(volatile unsigned*)CHSR_SET) = 1;
    else
        (*(volatile unsigned*)CSR_CLR) = 1;
    #endif
}

// Функция main попадет в секцию ".text.imu0"
__attribute__ ((section (".text.imu0")))
int main()
{
    cache_enable(0);
    volatile clock_t t0, t1, terr, dt[8];

    printf("Адреса ниже     0xd0000 - банки внутренней памяти, выше - DDR память: \n");
    printf("addr buff_im0 = %p\n", buff_im0);
    printf("addr buff_im1 = %p\n", buff_im1);
    printf("addr buff_im2 = %p\n", buff_im2);
    printf("addr buff_emi = %p\n", buff_emi);

    printf("addr buffn    = %p [0] = %x\n", buffn, buffn[0]);
    printf("addr buff123  = %p [2] = %x\n", buff123, buff123[2]);
    printf("addr buff456  = %p [0] = %x\n", buff456, buff456[0]);

    printf("addr main     = %p\n", main);
    printf("addr memcpy   = %p\n", memcpy);
    printf("addr fact     = %p\n", fact);
    printf("addr fact_imu = %p\n", fact_imu);
    printf("addr fact_emi = %p\n", fact_emi);
    printf("addr foo      = %p\n", foo);

    for(int CEN = 0; CEN < 2; CEN++) {
        cache_enable(CEN);
        printf ("\ncache_enabled=%d\n", CEN);

        t0 = clock();
        t0 = clock();
        t1 = clock();
        terr = t1 - t0; // clock overhead

        t0 = clock();
        memcpy(buff_im0, buff_im0 + 2, SIZE);
        t1 = clock();
        dt[0] = t1 - t0 - terr;

        t0 = clock();
        memcpy(buff_im0, buff_im1, SIZE);
        t1 = clock();
        dt[1] = t1 - t0 - terr;

        t0 = clock();
        memcpy(buff_im2, buff_im1, SIZE);
        t1 = clock();
        dt[2] = t1 - t0 - terr;

        t0 = clock();
        memcpy(buff_emi, buff_im0, SIZE);
        t1 = clock();
        dt[3]= t1 - t0 - terr;

        t0 = clock();
        memcpy(buff_im0, buff_emi, SIZE);
        t1 = clock();
        dt[4]= t1 - t0 - terr;

        volatile int f = 20;
        t0 = clock();
        f = fact_imu(f);
        t1 = clock();
        dt[5]= t1 - t0 - terr;

        t0 = clock();
        f = 20;
        f += fact_emi(f);
        t1 = clock();
        dt[6] = t1 - t0 - terr;

        printf("clock overhead: %ld clocks\n", terr);
        printf("memcpy imu0->imu0 : %ld ticks, %f ticks/32-bit-word\n", dt[0], float(dt[0]) / SIZE);
        printf("memcpy imu1->imu0 : %ld ticks, %f ticks/32-bit-word\n", dt[1], float(dt[1]) / SIZE);
        printf("memcpy imu1->imu2 : %ld ticks, %f ticks/32-bit-word\n", dt[2], float(dt[2]) / SIZE);
        printf("memcpy imu0->emi  : %ld ticks, %f ticks/32-bit-word\n", dt[3], float(dt[3]) / SIZE);
        printf("memcpy emi ->imu0 : %ld ticks, %f ticks/32-bit-word\n", dt[4], float(dt[4]) / SIZE);
        printf("fact_imu: %ld ticks\n", dt[5]);
        printf("fact_emi: %ld ticks\n", dt[6]);
    }

    memset(buffn, 0xBABADEDA, 4);
    memset(buff123, 0xBABADEDA, 4);
    memset(buff456, 0xBABADEDA, 4);

    return 0;
}
