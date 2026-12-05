#!/bin/bash
docker run -d --rm --name vied1 \
    --net tcc_rede \
    --cap-add NET_ADMIN \
    -e DISPLAY=$DISPLAY \
    -v /tmp/.X11-unix:/tmp/.X11-unix \
    -v ~/VIED:/VIED \
    -w /VIED/examples/VIED_25 \
    vied-inter python3 interface_vied.py
