# TCC - Funções de proteção 25, 27, 59, 81 e 86 em um IED virtual IEC 61850

Código do meu TCC em Engenharia Elétrica na UFC. A base é a versão do vIED e da vMU disponível no repositório [matheusxd8147/VIED](https://github.com/matheusxd8147/VIED). Em cima dela fui acrescentando as funções de proteção.

## Pastas

- `VIED_25` e `MU_25`: versão final, com as funções 25, 27, 59, 81 e 86 e as interfaces gráficas
- `VIED_27_59_81` e `MU_27_59_81`: etapa anterior, só com as funções 27, 59 e 81

Na versão final:

- Cada vMU tem um número de 1 a 5 no arquivo `ID_MU.txt`. Para a função 25 são duas cópias da pasta `MU_25`, uma com o número 1 (lado da linha, `VMU01`) e outra com o número 2 (lado da barra, `VMU02`)
- O vIED escolhe qual vMU é a da linha e qual é a da barra no arquivo `Origem_SV.txt`
- A função 25 compara tensão, frequência e ângulo da linha com os da barra antes de liberar o fechamento do disjuntor (ajustes em `Ajustes_25.txt`)
- Qualquer trip abre o disjuntor, e a função 86 impede o fechamento até o reset do trip (funções escolhidas em `Ajustes_86.txt`)

## Compilar

Baixar e compilar a biblioteca:

```bash
git clone https://github.com/matheusxd8147/VIED ~/VIED
cd ~/VIED
make
```

Baixar este repositório dentro da pasta da biblioteca:

```bash
git clone https://github.com/gesielsg/tcc-vied-iec61850
cd tcc-vied-iec61850
```

Fazer a segunda vMU, a da barra:

```bash
cp -r MU_25 MU2_25
echo 2 > MU2_25/ID_MU.txt
```

## Rodar

Cada programa roda num terminal, nesta ordem: vIED, vMU da linha e vMU da barra.

```bash
cd VIED_25
sudo python3 interface_vied.py
```

```bash
cd MU_25
sudo python3 interface_mu.py
```

```bash
cd MU2_25
sudo python3 interface_mu.py
```

As interfaces compilam e iniciam os programas. Sem elas, dá para compilar com `head -2 vied | bash` (ou `head -2 mu | bash`) e rodar com `sudo ./vied1 lo` (ou `sudo ./mu1 lo`).
