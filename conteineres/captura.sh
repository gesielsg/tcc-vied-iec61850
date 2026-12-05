#!/bin/bash
docker run -d --rm --name captura \
    --net tcc_rede \
    --cap-add NET_ADMIN --cap-add NET_RAW \
    -v ~/VIED:/VIED \
    vied-inter tcpdump -Z root -i eth0 -w /VIED/captura.pcap
