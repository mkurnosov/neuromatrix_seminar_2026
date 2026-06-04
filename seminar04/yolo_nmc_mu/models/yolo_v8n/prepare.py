#!/usr/bin/env python3
import os
import subprocess

FRAME_INPUT = "frame.bmp"
FRAME_OUTPUT = "frame08"
FRAME_WIDTH = "640"
FRAME_HEIGHT = "640"
FRAME_COLOR_FORMAT = "rgb"
FRAME_DR = "255.0"
FRAME_DG = "255.0"
FRAME_DB = "255.0"
FRAME_AR = "0.0"
FRAME_AG = "0.0"
FRAME_AB = "0.0"

MODEL_TYPE = "ONNX"
MODEL_INPUT = "model.onnx"
MODEL_OUTPUT_SINGLEUNIT = "model.nm8"
MODEL_OUTPUT_MULTIUNIT = "model_mu.nm8"
MODEL_WEIGHTS = ""

#__________________________________________________________________________________________________

form_command = lambda *args : [arg for arg in filter(None, args)]

bin_dir = os.path.join("..", "..", "bin")

compiler = os.path.join(bin_dir, "nmdlp_compiler_console")
image_converter = os.path.join(bin_dir, "nmdlp_image_converter_console")

command_convert_image = form_command(
    image_converter,
    FRAME_INPUT,
    FRAME_OUTPUT,
    FRAME_WIDTH,
    FRAME_HEIGHT,
    FRAME_COLOR_FORMAT,
    FRAME_DR,
    FRAME_DG,
    FRAME_DB,
    FRAME_AR,
    FRAME_AG,
    FRAME_AB
)
command_compile_singleunit = form_command(
    compiler,
    MODEL_TYPE,
    MODEL_INPUT,
    MODEL_OUTPUT_SINGLEUNIT,
    "0",
    MODEL_WEIGHTS
)
command_compile_multiunit = form_command(
    compiler,
    MODEL_TYPE,
    MODEL_INPUT,
    MODEL_OUTPUT_MULTIUNIT,
    "1",
    MODEL_WEIGHTS
)

subprocess.check_call(command_convert_image)
subprocess.check_call(command_compile_singleunit)
subprocess.check_call(command_compile_multiunit)
