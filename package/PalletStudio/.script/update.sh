#!/bin/bash

root=$1
cd "${root}/update/" || exit 1


update=$(find . -name "*.ducoserv" | head -n1)
update=${update#./}  # 去除路径前的 ./

if [ -n "${update}" ]; then
    sudo tar -xf "${update}"
    if [ $? -ne 0 ]; then
        sudo rm -rf "${root}/update/*"
        exit 1
    fi

    sudo rm -rf ${root}/palletstation
    sudo rm -rf ${root}/DMPallectFileSystem/dist
    sudo rm -rf ${root}/DMPallectFileSystem/globalization
    sudo rm -rf ${root}/3rdparty
    sudo rm -rf ${root}/run_lib
    sudo rm -rf ${root}/.config
    sudo rm -rf ${root}/.script

    target_dir=${root}/DMPallectFileSystem/
    source_dir=${root}/update/PalletStudio/DMPallectFileSystem/

    sudo cp ${root}/update/PalletStudio/palletstation ${root}/
    sudo cp -R ${root}/update/PalletStudio/run_lib ${root}/
    sudo cp -R ${source_dir}/dist ${target_dir}/
    sudo cp -R ${source_dir}/globalization ${target_dir}/
    sudo cp -R ${root}/update/PalletStudio/3rdparty ${root}/
    sudo cp -R ${root}/update/PalletStudio/.config ${root}/
    sudo cp -R ${root}/update/PalletStudio/.script ${root}/

    if [ ! -d "${target_dir}/project" ]; then
        sudo cp -R ${source_dir}/project ${target_dir}/
    else
        sudo rm -rf ${target_dir}/project/template
        sudo cp -R ${source_dir}/project/template ${target_dir}/project/
    fi

    sudo rm -rf ${target_dir}/config/liftingColumn
    sudo rm -rf ${target_dir}/config/robot
    sudo rm -rf ${target_dir}/config/safetySensor
    sudo rm -rf ${target_dir}/config/station

    sudo cp -R ${source_dir}/config/liftingColumn ${target_dir}/config/
    sudo cp -R ${source_dir}/config/robot ${target_dir}/config/
    sudo cp -R ${source_dir}/config/safetySensor ${target_dir}/config/
    sudo cp -R ${source_dir}/config/station ${target_dir}/config/

    if [ ! -d "${target_dir}/config/initConfig" ]; then
        sudo cp -R ${source_dir}/config/initConfig ${target_dir}/config/
    fi

    gripper_files=("gripper_0.json" "gripper_1.json" "gripper_2.json" "gripper_3.json" "gripper_4.json" "gripper_5.json" "gripper_6.json" "gripper_7.json")

    for file in "${gripper_files[@]}"; do
        if [ ! -f "${target_dir}/config/gripper/$file" ]; then
            cp ${source_dir}/config/gripper/$file ${target_dir}/config/gripper/
            if [ $? -eq 0 ]; then
                echo "$file copy successful"
            else
                echo "$file copy failed"
            fi
        else
            echo "$file already exists"
        fi
    done

    initconfig_files=("PalletStudio-V1.json" "PalletStudio-V2.json" "PalletStudio-VA.json" "PalletStudio-VB.json")

    for file in "${initconfig_files[@]}"; do
        if [ ! -f "${target_dir}/config/initConfig/$file" ]; then
            cp ${source_dir}/config/initConfig/$file ${target_dir}/config/initConfig/
            if [ $? -eq 0 ]; then
                echo "$file copy successful"
            else
                echo "$file copy failed"
            fi
        else
            echo "$file already exists"
        fi
    done

sleep 2
sudo rm -rf ${root}/update/*
fi
