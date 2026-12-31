#!/bin/bash
root=$1

cd ${root}/

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:${root}/run_lib
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:${root}/3rdparty/ducocobot
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:${root}/3rdparty/thrift

cd ${root}/
./palletstation ${root}/ &
