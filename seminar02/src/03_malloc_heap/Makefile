ifeq '$(findstring ;,$(PATH))' ';'
	detected_OS := Windows_NT
else
	detected_OS := $(shell uname -s 2>/dev/null || echo Unknown)
	detected_OS := $(patsubst CYGWIN%,Cygwin,$(detected_OS))
	detected_OS := $(patsubst MSYS%,MSYS,$(detected_OS))
	detected_OS := $(patsubst MINGW%,MSYS,$(detected_OS))
endif

ifeq ($(detected_OS),Windows_NT)
	SHELL=cmd
	OS_RM    = del
else
	OS_RM    = rm -f -r
endif

TARGET  = test.abs
TARGETD = testd.abs

all: $(TARGET) $(TARGETD)

ROOT         = ../../../..
CC           = nmc-g++
AS           = nmc-gcc
CXXFLAGS     = -O2 -Wall -mnmc4-float -D__NM6408__
CXXFLAGSD    = -O0 -Wall -mnmc4-float -D__NM6408__ -g
LIBS         = -Wl,--whole-archive -lnm6408load_nmc -lnm6408int_nmc -lnmc_io -lprintx-nmc4               -Wl,--no-whole-archive
LIBSD        = -Wl,--whole-archive -lnm6408load_nmc -lnm6408int_nmc -lnmc_io -lprintx-nmc4 -lnm6408_stub -Wl,--no-whole-archive
LIBDIRS      = -L"$(NM_CARD)/lib"     -L$(ROOT)/lib       -L$(NMC_DEVKIT)/lib
INCDIRS      = -I"$(NM_CARD)/include" -I$(ROOT)/include   -I$(NMC_DEVKIT)/include
LINKFLAGS    = -Wl,-Tnm_card.lds -Wl,-Map=test.map
LINKFLAGSD   = -Wl,-Tnm_card.lds -Wl,-Map=testd.map
SOURCES      = main.cpp

$(TARGET):  $(SOURCES) $(LINKER_SCRIPT) Makefile
	$(CC) -o $(TARGET)  $(SOURCES) $(CXXFLAGS)  $(INCDIRS) $(LIBDIRS) $(LIBS)  $(LINKFLAGS)

$(TARGETD): $(SOURCES) $(LINKER_SCRIPT) Makefile
	$(CC) -o $(TARGETD) $(SOURCES) $(CXXFLAGSD) $(INCDIRS) $(LIBDIRS) $(LIBSD) $(LINKFLAGSD)

run:
	nm_card_run -c0 -n0 -p -v $(TARGET)

rund:
	nm_card_run -c0 -n0 -p -v $(TARGETD)

monitor:
	nm_card_gdb_monitor 0 0 0 5555

gdb:
	nmc-gdb -ex "target remote 127.0.0.1:5555" $(TARGETD)

dump:
	nmc-objdump -d -x -s -l $(TARGET) > dump.dump

dumpd:
	nmc-objdump -d -x -s -l $(TARGETD) > dumpd.dump

clean:
	$(OS_RM) *.abs *.o *.map *.dump

