#!/bin/bash
root=$1

#拷贝到上级目录 
sudo cp -R ${root}/DMPallectFileSystem/project  $(dirname ${root})
#sudo rm -rf ${root}
