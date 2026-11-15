# vMU das funções 27, 59 e 81

A vMU gera as tensões e correntes do arquivo `AjustesMU.txt` e envia para o vIED em Sampled Values. Nesta etapa a frequência passou a ser lida do arquivo (linha 13), e a vMU relê o arquivo enquanto está rodando, para dar para mudar tensão e frequência durante o teste.

O `AjustesMU.txt` tem 13 linhas: corrente e ângulo das fases A, B e C, depois tensão e ângulo das fases A, B e C, e por último a frequência.

Para compilar e rodar:

```bash
head -2 mu | bash
sudo ./mu1 lo
```

Também dá para usar a interface:

```bash
sudo python3 interface.py
```
