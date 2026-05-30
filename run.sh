#!/bin/bash

gcc node.c -o node

gcc controller.c -o controller

./node A &
./node B &
./node C &
./node D &

sleep 1

./controller
