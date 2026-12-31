#!/bin/bash
root=$1

if [ -d  $(dirname ${root})/station_config ];then
    sudo cp -R $(dirname ${root})/station_config  ${root}/DMPallectFileSystem/
    sudo rm -rf $(dirname ${root})/station_config
fi

if [ -d  $(dirname ${root})/project ];then
    sudo rm -rf $(dirname ${root})/project/template
    sudo cp -R ${root}/DMPallectFileSystem/project/template  $(dirname ${root})/project/
    sudo rm -rf ${root}/DMPallectFileSystem/project
    sudo mv $(dirname ${root})/project  ${root}/DMPallectFileSystem/
fi
