#!/bin/bash

mpicxx -O3 -march=native -Wall yolo_mpi_nmc.cpp -o yolo_mpi_nmc `pkg-config --cflags --libs opencv4` \
       -I $NMDLP_HOME/include -L $NMDLP_HOME/lib -lnmdlp -lnmdlp_compiler -lnmdlp_image_converter


