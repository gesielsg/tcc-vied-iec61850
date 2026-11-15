# vIED com as funções 27, 59 e 81

Nesta etapa o vIED ganhou a função 81 (sub e sobrefrequência), a 27 (subtensão) e a 59 (sobretensão). Depois que uma função atua, o trip fica travado até o reset, que é feito modificando o arquivo `Reset_trip.txt`.

Os ajustes ficam em `Ajustes_27.txt`, `Ajustes_59.txt` e `Ajustes_81.txt`. Na 27 e na 59 são a partida em volts e o tempo em segundos. Na 81 são a partida e o tempo da subfrequência e depois os da sobrefrequência. Os ajustes das funções de sobrecorrente estão zerados.

Para compilar e rodar:

```bash
head -2 vied | bash
sudo ./vied1 lo
```

O vIED deve ser ligado antes da vMU. Para o reset do trip, em outro terminal:

```bash
touch Reset_trip.txt
```
