#!/bin/bash

CURDIR=`pwd`

./det models/yolo_v8n/model_mu.nm8 models/yolo_v8n/model.names
cp -f video_out.mp4 video_out_v8n_nmc_mu.mp4






