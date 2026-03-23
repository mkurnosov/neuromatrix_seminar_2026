#!/bin/sh

RCM_HOME=/usr/local/rc_module
RCM_BOARD="nm_card"
RCM_BOARD_PATH=$RCM_HOME/board-$RCM_BOARD

export PATH=$RCM_HOME/$RCM_BOARD/bin:$PATH
export LD_LIBRARY_PATH=$RCM_HOME/$RCM_BOARD/lib:$LD_LIBRARY_PATH

echo "===== NMC Cluster 0, core 0 ====="
nm_card_run nmc/nmc0_part.abs -p -c0 -n0

#echo "===== NMC Cluster 1, core 1 ====="
#nm_card_run nmc/nmc0_part.abs -p -c1 -n1 --args="9"
