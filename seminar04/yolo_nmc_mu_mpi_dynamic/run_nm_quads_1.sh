#!/bin/bash

mpiexec --host host1:5 \
        --map-by core --bind-to core \
        --report-bindings \
        -x LD_LIBRARY_PATH \
        ./yolo_mpi_nmc model/yolo_v8n/model_mu.nm8 data/video.mp4 output_mpi_q1.mp4 1




