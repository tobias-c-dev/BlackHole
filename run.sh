#!/bin/bash

cd ./.venv/bin
source activate
cd -

cd ./src || exit 1
g++ main.cpp -o sim.o && ./sim.o
cd -

cd ./analysis || exit 1
python3 sim_3D.py

deactivate