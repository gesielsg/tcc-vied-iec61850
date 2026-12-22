#!/bin/bash
PLACA=enp3s0
FAIXA=192.168.0.0/24
GATEWAY=192.168.0.1
INTERVALO=192.168.0.64/28

docker network create -d macvlan \
    --subnet=$FAIXA \
    --gateway=$GATEWAY \
    --ip-range=$INTERVALO \
    -o parent=$PLACA \
    tcc_rede
