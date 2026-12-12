#!/bin/bash
set -x

LIB_BASE_DIR=../../lib

CORE_BASE_DIR=$LIB_BASE_DIR/libcore

CORE_INC_DIR=$CORE_BASE_DIR/include

CORE_LIB_DIR=$CORE_BASE_DIR/core

CORE_OUT_DIR=$CORE_LIB_DIR/out

gcc -c vk_test.c -I $CORE_INC_DIR -I $(pkg-config --cflags --libs libpipewire-0.3)
gcc vk_test.o $CORE_OUT_DIR/libcore.a -o vk_test -lvulkan -lxcb -lxcb-icccm -lxcb-keysyms -lpipewire-0.3 -lm
./vk_test
