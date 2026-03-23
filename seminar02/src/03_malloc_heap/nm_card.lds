MEMORY
{
  NMMB0 :   ORIGIN = 0x00000200<<2, LENGTH = 0x00003e00<<2 /*~64 kB */
  NMMB1 :   ORIGIN = 0x00004000<<2, LENGTH = 0x00004000<<2 /* 64 kB */
  NMMB2 :   ORIGIN = 0x00008000<<2, LENGTH = 0x00004000<<2 /* 64 kB */
  NMMB3 :   ORIGIN = 0x0000c000<<2, LENGTH = 0x00004000<<2 /* 64 kB */
  NMMB4 :   ORIGIN = 0x00010000<<2, LENGTH = 0x00004000<<2 /* 64 kB */
  NMMB5 :   ORIGIN = 0x00014000<<2, LENGTH = 0x00004000<<2 /* 64 kB */
  NMMB6 :   ORIGIN = 0x00018000<<2, LENGTH = 0x00004000<<2 /* 64 kB */
  NMMB7 :   ORIGIN = 0x0001c000<<2, LENGTH = 0x00004000<<2 /* 64 kB */
  EMI_CPU : ORIGIN = 0x000d0000<<2, LENGTH = 0x07f30000<<2 /* 127 MB*/
}

SECTIONS
{
  .init      : ALIGN(0x8) {   *(.init);  } > EMI_CPU    	/*must preced any {*xxx.a:*;}  rule */
  .fini      : ALIGN(0x8) {   *(.fini);  } > EMI_CPU

  .libc      : ALIGN(0x8) {   *libc.a:*(.text* .data* .bss*);} > EMI_CPU  /* separate rule for .heap  is defined below */
  .libg      : ALIGN(0x8) {   *libg.a:*(.text* .data* .bss*);} > EMI_CPU  /* seperate rule for .heap  is defined below  */
  .load      : ALIGN(0x8) {   *libnm6408load_nmc.a:*;  } > EMI_CPU
  .stub      : ALIGN(0x8) {   *libnm6408_stub.a:*;     } > EMI_CPU
  .printx    : ALIGN(0x8) {   *libprintx-nmc4.a:*;     } > EMI_CPU
  .nmc_io    : ALIGN(0x8) {   *libnmc_io.a:*(.data* .stub* .text*); } > EMI_CPU /* separate rule for .rpc_services is defined below */
  .libgcc    : ALIGN(0x8) {   *libgcc.a:*;             } > NMMB0 /*arithmetic operators are preferred to be located in internal memory*/
  .libint    : ALIGN(0x8) {   *libnm6408int_nmc.a:*;   } > NMMB0 /*clock and interrupts are preferred to be located in internal memory*/

  .text      : ALIGN(0x8) {   *(.text);     } > NMMB0
  .data      : ALIGN(0x8) {   *(.data);     } > NMMB1
  .stack     : ALIGN(0x8) {   *(.stack);    } > NMMB1
  .bss       : ALIGN(0x8) {   *(.bss);      } > NMMB2

  .bss.imu0  : ALIGN(0x8) {   *(.bss.imu0); } > NMMB0
  .bss.imu1  : ALIGN(0x8) {   *(.bss.imu1); } > NMMB1
  .bss.imu2  : ALIGN(0x8) {   *(.bss.imu2); } > NMMB2
  .bss.imu3  : ALIGN(0x8) {   *(.bss.imu3); } > NMMB3
  .bss.imu4  : ALIGN(0x8) {   *(.bss.imu4); } > NMMB4
  .bss.imu5  : ALIGN(0x8) {   *(.bss.imu5); } > NMMB5
  .bss.imu6  : ALIGN(0x8) {   *(.bss.imu6); } > NMMB6
  .bss.imu7  : ALIGN(0x8) {   *(.bss.imu7); } > NMMB7
  .bss.emi   : ALIGN(0x8) {   *(.bss.*);    } > EMI_CPU

  .text.imu0 : ALIGN(0x8) {   *(.text.imu0); } > NMMB0
  .text.imu1 : ALIGN(0x8) {   *(.text.imu1); } > NMMB1
  .text.imu2 : ALIGN(0x8) {   *(.text.imu2); } > NMMB2
  .text.imu3 : ALIGN(0x8) {   *(.text.imu3); } > NMMB3
  .text.imu4 : ALIGN(0x8) {   *(.text.imu4); } > NMMB4
  .text.imu5 : ALIGN(0x8) {   *(.text.imu5); } > NMMB5
  .text.imu6 : ALIGN(0x8) {   *(.text.imu6); } > NMMB6
  .text.imu7 : ALIGN(0x8) {   *(.text.imu7); } > NMMB7
  .text.emi  : ALIGN(0x8) {   *(.text.*);    } > EMI_CPU

  .data.imu0 : ALIGN(0x8) {   *(.data.imu0); } > NMMB0
  .data.imu1 : ALIGN(0x8) {   *(.data.imu1); } > NMMB1
  .data.imu2 : ALIGN(0x8) {   *(.data.imu2); } > NMMB2
  .data.imu3 : ALIGN(0x8) {   *(.data.imu3); } > NMMB3
  .data.imu4 : ALIGN(0x8) {   *(.data.imu4); } > NMMB4
  .data.imu5 : ALIGN(0x8) {   *(.data.imu5); } > NMMB5
  .data.imu6 : ALIGN(0x8) {   *(.data.imu6); } > NMMB6
  .data.imu7 : ALIGN(0x8) {   *(.data.imu7); } > NMMB7
  .data.emi  : ALIGN(0x8) {   *(.data.*);    } > EMI_CPU

  .bss.imu0  : ALIGN(0x8) {   *(.bss.imu0);  } > NMMB0
  .bss.imu1  : ALIGN(0x8) {   *(.bss.imu1);  } > NMMB1
  .bss.imu2  : ALIGN(0x8) {   *(.bss.imu2);  } > NMMB2
  .bss.imu3  : ALIGN(0x8) {   *(.bss.imu3);  } > NMMB3
  .bss.imu4  : ALIGN(0x8) {   *(.bss.imu4);  } > NMMB4
  .bss.imu5  : ALIGN(0x8) {   *(.bss.imu5);  } > NMMB5
  .bss.imu6  : ALIGN(0x8) {   *(.bss.imu6);  } > NMMB6
  .bss.imu7  : ALIGN(0x8) {   *(.bss.imu7);  } > NMMB7
  .bss.emi   : ALIGN(0x8) {   *(.bss.*);     } > EMI_CPU

  .rpc_services.bss : ALIGN(0x8)  {   *(.rpc_services.bss)  } > EMI_CPU
  .rpc_services     : ALIGN(0x8)  {   *(.rpc_services);     } > EMI_CPU

  .heap : ALIGN(0x8) /* must have explicit rule */
  {
    *(.heap);
    . = ORIGIN(NMMB0) + LENGTH(NMMB0);
    __HEAP_0_END = .;
  } > NMMB0

  .heap1 : ALIGN(0x8) /* must have explicit rule  */
  {
    *(.heap1);
    . = ORIGIN(NMMB1) + LENGTH(NMMB1);
    __HEAP_1_END = .;
  } > NMMB1

  .heap2 : ALIGN(0x8)
  {
    *(.heap2);
    . = ORIGIN(NMMB2) + LENGTH(NMMB2);
    __HEAP_2_END = .;
  } > NMMB2

  .heap3 : ALIGN(0x8)
  {
    *(.heap3);
    . = ORIGIN(NMMB3) + LENGTH(NMMB3);
    __HEAP_3_END = .;
  } > NMMB3
  .heap4 : ALIGN(0x8)
  {
    *(.heap4);
    . = ORIGIN(NMMB4) + LENGTH(NMMB4);
    __HEAP_4_END = .;
  } > NMMB4
  .heap5 : ALIGN(0x8)
  {
    *(.heap5);
    . = ORIGIN(NMMB5) + LENGTH(NMMB5);
    __HEAP_5_END = .;
  } > NMMB5
  .heap6 : ALIGN(0x8)
  {
    *(.heap6);
    . = ORIGIN(NMMB6) + LENGTH(NMMB6);
    __HEAP_6_END = .;
  } > NMMB6
  .heap7 : ALIGN(0x8)
  {
    *(.heap7);
    . = ORIGIN(NMMB7) + LENGTH(NMMB7);
    __HEAP_7_END = .;
  } > NMMB7
  .heap8 : ALIGN(0x8)
  {
    *(.heap8);
    . = ORIGIN(EMI_CPU) + LENGTH(EMI_CPU);
    __HEAP_8_END = .;
  } > EMI_CPU
}
