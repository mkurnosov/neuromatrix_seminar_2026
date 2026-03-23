#!/bin/sh

RCM_HOME=/usr/local/rc_module
RCM_BOARD="nm_card"
RCM_BOARD_PATH=$RCM_HOME/board-$RCM_BOARD

export PATH=$RCM_HOME/$RCM_BOARD/bin:$PATH
export LD_LIBRARY_PATH=$RCM_HOME/$RCM_BOARD/lib:$LD_LIBRARY_PATH

# nm_card_run
# -c<num> Select cluster to work (-1; 0; 1; 2; 3)
# (default: -1)
# -n<num> Select core to work (-1; 0; 1; 2; 3)
# (default: -1)

echo "===== Central ARM ====="
nm_card_run arm/central_arm_part.elf -p -c-1 -n-1 --args="10"

#echo "===== Cluster ARM ====="
#nm_card_run arm/cluster_arm_part.elf -p -c0 -n-1 --args="9"

