# TCC - Funções de proteção 25, 27, 59, 81 e 86 em um IED virtual IEC 61850

Código do meu TCC em Engenharia Elétrica na UFC. A base é a versão do vIED e da vMU disponível no repositório [matheusxd8147/VIED](https://github.com/matheusxd8147/VIED). Em cima dela fui acrescentando as funções de proteção.

O repositório já tem tudo o que é preciso para compilar e rodar, sem baixar nada de outro lugar. As pastas `src`, `hal`, `config` e `make` são a biblioteca [libIEC61850](https://github.com/mz-automation/libiec61850) (MZ Automation, versão 1.5.0, licença GPLv3 no arquivo `COPYING`), copiada do repositório matheusxd8147/VIED, que é a mesma versão com que o vIED e a vMU foram desenvolvidos.

## Pastas

- `examples/VIED_25`: vIED com as funções 25, 27, 59, 81 e 86 e a interface gráfica
- `examples/MU_25`: vMU com a interface gráfica
- `examples/conteineres`: Dockerfile e scripts para rodar o vIED e as vMUs em contêineres Docker

Funcionamento:

- Cada vMU tem um número de 1 a 16 no arquivo `ID_MU.txt`. Para a função 25 são duas cópias da pasta `MU_25`, uma com o número 1 (lado da linha, `VMU01`) e outra com o número 2 (lado da barra, `VMU02`)
- O vIED escolhe qual vMU é a da linha e qual é a da barra no arquivo `Origem_SV.txt` (barra 0 quando não há vMU de barra)
- A função 25 compara tensão, frequência e ângulo da linha com os da barra antes de liberar o fechamento do disjuntor (ajustes em `Ajustes_25.txt`)
- Com o tempo máximo da função 25 (sétima linha do `Ajustes_25.txt`), um comando de fechar sem sincronismo fica esperando. Se o sincronismo chegar dentro desse tempo, o disjuntor fecha; se não, o vIED indica falha de sincronismo e não aceita mais o fechamento até o reset do trip. Com 0, o comando sem sincronismo é recusado na hora
- Qualquer trip abre o disjuntor, e a função 86 impede o fechamento até o reset do trip (funções escolhidas em `Ajustes_86.txt`)

## Compilar

Os programas foram feitos para Linux (testados no Ubuntu pelo WSL). É preciso ter `gcc`, `make` e, para as interfaces, `python3-tk`:

```bash
sudo apt install gcc make python3-tk
```

Baixar o repositório na pasta `~/VIED` e compilar a biblioteca:

```bash
git clone https://github.com/gesielsg/tcc-vied-iec61850 ~/VIED
cd ~/VIED
make
```

Fazer a segunda vMU, a da barra:

```bash
cd ~/VIED/examples
cp -r MU_25 MU2_25
echo 2 > MU2_25/ID_MU.txt
```

## Rodar

Cada programa roda num terminal, nesta ordem: vIED, vMU da linha e vMU da barra.

```bash
cd ~/VIED/examples/VIED_25
sudo python3 interface_vied.py
```

```bash
cd ~/VIED/examples/MU_25
sudo python3 interface_mu.py
```

```bash
cd ~/VIED/examples/MU2_25
sudo python3 interface_mu.py
```

As interfaces compilam e iniciam os programas. Sem elas, dá para compilar com `head -2 vied | bash` (ou `head -2 mu | bash`) e rodar com `sudo ./vied1 lo` (ou `sudo ./mu1 lo`).

## Contêineres

Os scripts da pasta `conteineres` usam as pastas em `~/VIED/examples`. O par 1 usa `VIED_25`, `MU_25` e `MU2_25`, e o par 2 usa `VIED2_25` e `MU3_25`, que são cópias de `VIED_25` e `MU_25` com outros números. Primeiro rodar `imagem.sh` e `rede_bridge.sh` (ou `rede_macvlan.sh`, para usar a placa de rede do computador), depois um script para cada vIED e vMU.
