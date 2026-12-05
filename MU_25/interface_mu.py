#!/usr/bin/env python3
import os
import signal
import subprocess
import tkinter as tk
from tkinter import messagebox, ttk

PASTA = os.path.dirname(os.path.abspath(__file__))

#Ordem do AjustesMU.txt
CHAVES = ["ia", "aia", "ib", "aib", "ic", "aic", "va", "ava", "vb", "avb", "vc", "avc", "f"]

#Cores
FUNDO = "#eef2f7"
CARTAO = "#ffffff"
TEXTO = "#1f2d3d"
CINZA = "#7d8fa1"
BORDA = "#ccd7e2"
VERMELHO = "#c0392b"
COR_FASE = {"A": "#d9534f", "B": "#dda033", "C": "#3d7fd9"}
FONTE = "DejaVu Sans"


class InterfaceMU(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Ajustes e execução da MU")
        self.configure(bg=FUNDO)
        self.columnconfigure(0, weight=1)

        self.campos = {}
        self.processo = None
        self.valores = None
        self.id_rodando = None
        self.numero = tk.StringVar(value="1")

        titulo = tk.Label(self, text="Ajustes e execução da MU", font=(FONTE, 15, "bold"),
                          bg="#15263a", fg="white", anchor="w", padx=18, pady=14)
        titulo.grid(row=0, column=0, sticky="ew")

        corpo = tk.Frame(self, bg=FUNDO, padx=16, pady=16)
        corpo.grid(row=1, column=0, sticky="ew")
        corpo.columnconfigure(0, weight=1)

        #Correntes e tensões
        self.criar_trifasico(corpo, "CORRENTES", 0, "i", "A")
        self.criar_trifasico(corpo, "TENSÕES", 1, "v", "V")

        #Frequência
        cartao = self.criar_cartao(corpo, "FREQUÊNCIA", 2)
        self.criar_etiqueta(cartao, "Sistema", "#5a6b7b", 1)
        self.criar_campo(cartao, "f", 1, 1, "Hz")

        #Identificação
        self.criar_identificacao(corpo, 3)

        #Botões
        botoes = tk.Frame(corpo, bg=FUNDO)
        botoes.grid(row=4, column=0, sticky="w")
        self.botao_rodar = self.criar_botao(botoes, "Gerar + Compilar + Rodar", "#1f8a4c", "white", self.rodar, 0, 0)
        self.botao_gerar = self.criar_botao(botoes, "Só gerar TXT", "#dde5ed", TEXTO, self.gerar, 0, 1)
        self.botao_parar = self.criar_botao(botoes, "Parar MU", "#a63d3d", "white", self.parar, 1, 0)
        self.botao_sair = self.criar_botao(botoes, "Sair", "#dde5ed", TEXTO, self.sair, 1, 1)

        #Painel
        self.painel = tk.Label(self, text="\n\n", font=("DejaVu Sans Mono", 10), bg="#10202f",
                               fg="#d5e4f2", justify="left", anchor="w", padx=14, pady=10)
        self.painel.grid(row=2, column=0, sticky="ew", padx=16, pady=(0, 16))

        self.carregar_arquivos()
        self.atualizar_botoes()
        self.bind("<Return>", self.tecla_enter)
        self.protocol("WM_DELETE_WINDOW", self.sair)

    #Montagem da tela

    def criar_cartao(self, pai, titulo, linha):
        cartao = tk.Frame(pai, bg=CARTAO, highlightbackground=BORDA, highlightthickness=1)
        cartao.grid(row=linha, column=0, sticky="ew", pady=(0, 12))
        rotulo = tk.Label(cartao, text=titulo, font=(FONTE, 9, "bold"), bg=CARTAO, fg=CINZA)
        rotulo.grid(row=0, column=0, columnspan=3, sticky="w", padx=14, pady=(10, 2))
        return cartao

    def criar_etiqueta(self, pai, texto, cor, linha):
        if texto == "Sistema":
            espaco_baixo = 12
        else:
            espaco_baixo = 4
        etiqueta = tk.Label(pai, text="  " + texto + "  ", font=(FONTE, 9, "bold"), bg=cor, fg="white")
        etiqueta.grid(row=linha, column=0, padx=(14, 4), pady=(4, espaco_baixo), sticky="w")

    def criar_campo(self, pai, chave, linha, coluna, unidade):
        caixa = tk.Frame(pai, bg=CARTAO)
        caixa.grid(row=linha, column=coluna, padx=6, pady=4)
        campo = tk.Entry(caixa, width=9, justify="right", font=(FONTE, 10), relief="flat",
                         highlightthickness=1, highlightbackground=BORDA)
        campo.grid(row=0, column=0, ipady=4, ipadx=4)
        tk.Label(caixa, text=unidade, font=(FONTE, 8), bg=CARTAO, fg=CINZA).grid(row=0, column=1, padx=(4, 0))
        self.campos[chave] = campo

    def criar_trifasico(self, pai, titulo, linha, grandeza, unidade):
        cartao = self.criar_cartao(pai, titulo, linha)
        tk.Label(cartao, text="Módulo (" + unidade + ")", font=(FONTE, 8), bg=CARTAO, fg=CINZA).grid(row=1, column=1)
        tk.Label(cartao, text="Ângulo (graus)", font=(FONTE, 8), bg=CARTAO, fg=CINZA).grid(row=1, column=2)
        linha_fase = 2
        for fase in ["A", "B", "C"]:
            self.criar_etiqueta(cartao, "Fase " + fase, COR_FASE[fase], linha_fase)
            self.criar_campo(cartao, grandeza + fase.lower(), linha_fase, 1, unidade)
            self.criar_campo(cartao, "a" + grandeza + fase.lower(), linha_fase, 2, "°")
            linha_fase = linha_fase + 1
        tk.Frame(cartao, bg=CARTAO, height=8).grid(row=5, column=0)

    def criar_identificacao(self, pai, linha):
        cartao = self.criar_cartao(pai, "IDENTIFICAÇÃO", linha)

        tk.Label(cartao, text="Número da vMU", font=(FONTE, 8), bg=CARTAO, fg=CINZA).grid(
            row=1, column=0, sticky="w", padx=(14, 4))
        self.campo_numero = tk.Spinbox(cartao, from_=1, to=16, width=5, textvariable=self.numero,
                                       justify="right", font=(FONTE, 10), relief="flat",
                                       highlightthickness=1, highlightbackground=BORDA)
        self.campo_numero.grid(row=2, column=0, sticky="w", padx=(14, 4), pady=(0, 12), ipady=3)

        redes = sorted(os.listdir("/sys/class/net"))
        if "lo" in redes:
            redes.remove("lo")
            redes.insert(0, "lo")
        tk.Label(cartao, text="Rede", font=(FONTE, 8), bg=CARTAO, fg=CINZA).grid(
            row=1, column=2, sticky="w", padx=(10, 14))
        self.rede = ttk.Combobox(cartao, values=redes, width=10, font=(FONTE, 9))
        if redes:
            self.rede.set(redes[0])
        else:
            self.rede.set("lo")
        self.rede.grid(row=2, column=2, sticky="w", padx=(10, 14), pady=(0, 12))

    def criar_botao(self, pai, texto, fundo, cor_texto, comando, linha, coluna):
        botao = tk.Button(pai, text=texto, command=comando, bg=fundo, fg=cor_texto,
                          font=(FONTE, 10, "bold"), relief="flat", bd=0, highlightthickness=0,
                          padx=14, pady=8)
        botao.grid(row=linha, column=coluna, padx=(0, 8), pady=3, sticky="w")
        return botao

    #Arquivos

    def carregar_arquivos(self):
        caminho = os.path.join(PASTA, "AjustesMU.txt")
        if os.path.exists(caminho):
            numeros = open(caminho).read().split()
            for i in range(min(len(CHAVES), len(numeros))):
                self.campos[CHAVES[i]].insert(0, numeros[i])

        caminho = os.path.join(PASTA, "ID_MU.txt")
        if os.path.exists(caminho):
            linhas = open(caminho).read().split()
            if len(linhas) >= 1:
                self.numero.set(linhas[0])

    def gravar_arquivo(self, nome, conteudo):
        caminho = os.path.join(PASTA, nome)
        temporario = caminho + ".tmp"
        with open(temporario, "w") as arquivo:
            arquivo.write(conteudo)
        os.replace(temporario, caminho)

    #Botões

    def gerar(self):
        valores = []
        tem_erro = False
        for chave in CHAVES:
            texto = self.campos[chave].get().replace(",", ".")
            try:
                valores.append(float(texto))
                self.campos[chave].configure(highlightbackground=BORDA, highlightthickness=1)
            except ValueError:
                self.campos[chave].configure(highlightbackground=VERMELHO, highlightthickness=2)
                tem_erro = True

        numero = self.numero.get().strip()
        if numero in [str(n) for n in range(1, 17)]:
            self.campo_numero.configure(highlightbackground=BORDA, highlightthickness=1)
        else:
            self.campo_numero.configure(highlightbackground=VERMELHO, highlightthickness=2)
            tem_erro = True

        if tem_erro:
            messagebox.showerror("MU", "Corrija os campos em vermelho.", parent=self)
            return False

        if not self.rodando():
            self.gravar_arquivo("ID_MU.txt", numero + "\n")

        texto = ""
        for valor in valores:
            texto = texto + f"{valor:.10g}\n"
        self.gravar_arquivo("AjustesMU.txt", texto)

        self.valores = valores
        self.mostrar_valores()
        return True

    def rodar(self):
        if not self.gerar():
            return
        self.id_rodando = int(self.numero.get())
        rede = self.rede.get().strip()
        if rede == "":
            rede = "lo"

        comandos = []
        executavel = "./mu1"
        for linha in open(os.path.join(PASTA, "mu")).read().splitlines():
            if linha.startswith("./"):
                executavel = linha.split()[0]
            elif linha.strip() != "" and not linha.startswith("#"):
                comandos.append(linha)
        comandos.append("exec " + executavel + " " + rede)

        self.processo = subprocess.Popen(["bash", "-e", "-c", "\n".join(comandos)], cwd=PASTA,
                                         start_new_session=True)
        self.atualizar_botoes()
        self.mostrar_valores()
        self.after(200, self.acompanhar)

    def parar(self):
        processo = self.processo
        self.enviar_sinal(processo, signal.SIGINT)
        self.after(3000, self.enviar_sinal, processo, signal.SIGKILL)

    def sair(self):
        if self.rodando():
            resposta = messagebox.askyesno("MU", "A MU ainda está rodando. Encerrar e sair?", parent=self)
            if not resposta:
                return
            self.enviar_sinal(self.processo, signal.SIGKILL)
        self.destroy()

    def tecla_enter(self, evento):
        self.gerar()

    #Acompanhamento da vMU

    def rodando(self):
        return self.processo is not None and self.processo.poll() is None

    def enviar_sinal(self, processo, sinal):
        if processo is not None and processo.poll() is None:
            try:
                os.killpg(os.getpgid(processo.pid), sinal)
            except OSError:
                pass

    def atualizar_botoes(self):
        if self.rodando():
            self.botao_rodar.configure(state="disabled")
            self.botao_parar.configure(state="normal")
            self.campo_numero.configure(state="disabled")
            self.rede.configure(state="disabled")
        else:
            self.botao_rodar.configure(state="normal")
            self.botao_parar.configure(state="disabled")
            self.campo_numero.configure(state="normal")
            self.rede.configure(state="normal")

    def acompanhar(self):
        if self.rodando():
            self.after(200, self.acompanhar)
            return
        self.atualizar_botoes()
        self.mostrar_valores()
        if self.processo.returncode not in [0, 130, -2, -9, -15, 143]:
            messagebox.showerror("MU", "A compilação ou a MU terminou com código "
                                 + str(self.processo.returncode) + ". Veja o terminal.", parent=self)

    def mostrar_valores(self):
        if self.processo is None:
            return
        if self.rodando() and self.valores is not None:
            valores = self.valores
        else:
            valores = [0] * 13
        v = {}
        for i in range(13):
            v[CHAVES[i]] = f"{valores[i]:g}"

        correntes = []
        tensoes = []
        for fase in ["a", "b", "c"]:
            correntes.append(f"I{fase} {v['i' + fase]:>5}∠{v['ai' + fase] + '°':<5}")
            tensoes.append(f"V{fase} {v['v' + fase]:>5}∠{v['av' + fase] + '°':<5}")
        texto = "  ".join(correntes) + "\n" + "  ".join(tensoes) + "\nf " + v["f"] + " Hz"

        if self.rodando() and self.id_rodando is not None:
            numero = self.id_rodando
            texto = texto + f"   |   VMU{numero:02d}, MMS {119 + numero}, rede {self.rede.get()}"
        self.painel.configure(text=texto)


InterfaceMU().mainloop()
