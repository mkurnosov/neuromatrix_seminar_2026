#include <iostream>
#include <stdlib.h>

#include "nm_card_load.h"
#include "io_host.h"

using namespace std;
const char *NM0_PART_FILE_NAME = "./nmc/nmc0_part.abs";
const char *NM1_PART_FILE_NAME = "./nmc/nmc1_part.abs";
const char *NM2_PART_FILE_NAME = "./nmc/nmc2_part.abs";
const char *NM3_PART_FILE_NAME = "./nmc/nmc3_part.abs";
const char *CCPU_PART_FILE_NAME = "./arm/central_arm_part.elf";
const char *PC_PART_FILE_NAME = "./arm/cluster_arm_part.elf";

int main()
{
    const char *arm_name = CCPU_PART_FILE_NAME;
    const char *nmc_name = NM0_PART_FILE_NAME;

    unsigned int boardCount;
    if (PL_GetBoardCount(&boardCount) != PL_OK) {
        cout << "ERROR: Failed get count of boards!\n";
        exit(1);
    }
    if (boardCount < 1) {
        cout << "ERROR: Failed find board!\n";
        exit(2);
    }

    PL_Board *board;
    if (PL_GetBoardDesc(0, &board) != PL_OK) {
        cout << "ERROR: Failed open board!\n";
        exit(3);
    }

#if 0
    if (PL_ResetBoard(board) != PL_OK) {
        cout << "ERROR: Failed reset board!\n";
        PL_CloseBoardDesc(board);
        exit(4);
    }

    if (PL_LoadInitCode(board) != PL_OK) {
        cout << "ERROR: Failed load init code!\n";
        PL_CloseBoardDesc(board);
        exit(5);
    }
#endif

    const char *filename = nmc_name;
    PL_CoreNo core = {.nm_id = 2, .cluster_id = 1};

    PL_Access *access;
    if ((PL_GetAccess(board, &core, &access) != PL_OK) ||
        (PL_LoadProgramFile(access, filename) != PL_OK))
    {
        cout << "ERROR: Failed access or load arm processor!\n";
        PL_CloseBoardDesc(board);
        exit(6);
    }

    IO_Service *service;
    service = IO_ServiceStart(access, NULL, NULL, NULL);

    PL_Word status;
    PL_Word result;
    int is_finished = 0;
    do {
        if (PL_GetStatus(access, &status) == PL_OK) {
            if (status == PROGRAM_FINISHED)
                is_finished = 1;
        }
    } while (!is_finished);

    PL_GetResult(access, &result);
    cout << "Result: " << result << "\n";

    IO_ServiceStop(&service, NULL);
    PL_CloseAccess(access);
    PL_CloseBoardDesc(board);
    return 0;
}
