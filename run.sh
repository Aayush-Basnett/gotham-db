#!/bin/bash
set -e #exit if any command fails
set -x #print commands before executing them
make clean
make
./bin/gothamdb
