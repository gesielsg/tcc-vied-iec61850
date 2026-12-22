#!/usr/bin/env python3
import os
import re
import signal
import subprocess
import sys
import threading
import time
import tkinter as tk
from tkinter import messagebox, ttk

PASTA = os.path.dirname(os.path.abspath(__file__))
NUMERO = re.match(r"VIED(\d*)_", os.path.basename(PASTA))
NOME = "vIED " + NUMERO.group(1) if NUMERO and NUMERO.group(1) else "vIED 1"

#Curvas IEC
CURVAS = {"Inversa": (0.14, 0.02),
          "Moderadamente Inversa": (0.05, 0.04),
          "Muito Inversa": (13.5, 1.0),
          "Extremamente Inversa": (80.0, 2.0)}

#Funções de sobrecorrente
SOBRECORRENTE = [["50", "Instantânea", ["pk"]],
                 ["50N", "Instantânea de neutro", ["pk"]],
                 ["51", "Temporizada", ["pk", "curva", "dial"]],
                 ["51V", "Temporizada com restrição de tensão", ["pk", "vn", "curva", "dial"]],
                 ["51N", "Temporizada de neutro", ["pk", "curva", "dial"]],
                 ["67", "Direcional temporizada", ["pk", "curva", "dial", "atm"]],
                 ["67N", "Direcional temporizada de neutro", ["pk", "curva", "dial", "atm"]]]

#Colunas da sobrecorrente
COLUNAS = {"pk": ("Pick-up (A)", 3),
           "vn": ("Tensão nom. (V)", 4),
           "curva": ("Curva", 5),
           "dial": ("Dial", 6),
           "atm": ("ATM (°)", 7)}

#Funções 27, 59, 81 e 25
TENSAO = [["27", "Subtensão", [["pk", "Pick-up", "V"], ["t", "Tempo", "s"]]],
          ["59", "Sobretensão", [["pk", "Pick-up", "V"], ["t", "Tempo", "s"]]],
          ["81", "Sub e sobrefrequência", [["pk_u", "81U", "Hz"], ["t_u", "Tempo", "s"],
                                           ["pk_o", "81O", "Hz"], ["t_o", "Tempo", "s"]]],
          ["25", "Verificação de sincronismo", [["dv", "Dif. V", "V"], ["df", "Dif. f", "Hz"],
                                                ["da", "Dif. ângulo", "°"], ["vmin", "V mín.", "V"],
                                                ["t", "Tempo", "s"], ["lm", "Linha morta", "V"],
                                                ["tmax", "Tempo máx.", "s"]]]]

#Bloqueio 86
CODIGOS_86 = ["50", "50N", "51", "51V", "51N", "67", "67N", "27", "59", "81U", "81O"]

#Cores
FUNDO = "#eef2f7"
CARTAO = "#ffffff"
TEXTO = "#1f2d3d"
CINZA = "#7d8fa1"
BORDA = "#ccd7e2"
VERMELHO = "#c0392b"
APAGADO = "#b7c3cf"
COR_FUNCAO = {"50": "#d9534f", "51": "#3d7fd9", "67": "#8e5bd0", "27": "#d98b2b",
              "59": "#b5527a", "81": "#2f9c8f", "25": "#5b7fa6"}
FONTE = "DejaVu Sans"

CODIGO_TERMINAL = re.compile(r"\x1b\[[0-9;?]*[A-Za-z]")

def ler_numero(texto):
    try:
        return float(texto.strip().replace(",", "."))
    except ValueError:
        return None

def escrever_numero(valor):
    return f"{valor:.6f}".rstrip("0").rstrip(".")


class InterfaceVIED(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Ajustes e execução do " + NOME)
        self.configure(bg=FUNDO)
        ttk.Style(self).theme_use("clam")

        self.ativa = {}
        self.campos = {}
        self.curvas = {}
        self.etiquetas = {}
        self.processo = None
        self.tela = ""

        titulo = tk.Label(self, text="Ajustes e execução do " + NOME, font=(FONTE, 15, "bold"),
                          bg="#15263a", fg="white", anchor="w", padx=18, pady=14)
        titulo.grid(row=0, column=0, columnspan=2, sticky="ew")

        corpo = tk.Frame(self, bg=FUNDO, padx=16, pady=16)
        corpo.grid(row=1, column=0, sticky="nw")
        self.criar_sobrecorrente(corpo)
        self.criar_tensao(corpo)
        self.criar_bloqueio(corpo)
        self.criar_comunicacao(corpo)

        botoes = tk.Frame(corpo, bg=FUNDO)
        botoes.grid(row=4, column=0, sticky="w")
        self.botao_rodar = self.criar_botao(botoes, "Gerar + Compilar + Rodar", "#1f8a4c", "white", self.rodar, 0)
        self.botao_gerar = self.criar_botao(botoes, "Só gerar TXT", "#dde5ed", TEXTO, self.gerar, 1)
        self.botao_parar = self.criar_botao(botoes, "Parar vIED", "#a63d3d", "white", self.parar, 2)
        self.botao_reset = self.criar_botao(botoes, "Reset do trip", "#c77a1c", "white", self.resetar, 3)
        self.botao_fechar = self.criar_botao(botoes, "Fechar disjuntor", "#2d5d8a", "white", self.fechar_disjuntor, 4)
        self.botao_abrir = self.criar_botao(botoes, "Abrir disjuntor", "#2d5d8a", "white", self.abrir_disjuntor, 5)
        self.botao_sair = self.criar_botao(botoes, "Sair", "#dde5ed", TEXTO, self.sair, 6)

        #Painel
        self.painel = tk.Label(self, text="", font=("DejaVu Sans Mono", 9), bg="#10202f", fg="#d5e4f2",
                               width=68, height=30, justify="left", anchor="nw", padx=14, pady=12)
        self.painel.grid(row=1, column=1, sticky="ns", padx=(0, 16), pady=16)

        self.carregar_arquivos()
        self.atualizar_botoes()
        self.bind("<Return>", self.tecla_enter)
        self.protocol("WM_DELETE_WINDOW", self.sair)

    #Montagem da tela

    def criar_cartao(self, pai, titulo, linha):
        cartao = tk.Frame(pai, bg=CARTAO, highlightbackground=BORDA, highlightthickness=1)
        cartao.grid(row=linha, column=0, sticky="ew", pady=(0, 12))
        rotulo = tk.Label(cartao, text=titulo, font=(FONTE, 9, "bold"), bg=CARTAO, fg=CINZA)
        rotulo.grid(row=0, column=0, columnspan=8, sticky="w", padx=14, pady=(10, 4))
        return cartao

    def criar_botao(self, pai, texto, fundo, cor_texto, comando, coluna):
        botao = tk.Button(pai, text=texto, command=comando, bg=fundo, fg=cor_texto,
                          font=(FONTE, 10, "bold"), relief="flat", bd=0, highlightthickness=0,
                          padx=14, pady=8)
        botao.grid(row=0, column=coluna, padx=(0, 8))
        return botao

    def criar_funcao(self, cartao, cod, nome, linha, largura):
        self.ativa[cod] = tk.BooleanVar()
        caixa = tk.Checkbutton(cartao, variable=self.ativa[cod], bg=CARTAO, activebackground=CARTAO,
                               selectcolor="white", highlightthickness=0, bd=0,
                               command=lambda: self.aplicar_estado(cod))
        caixa.grid(row=linha, column=0, padx=(14, 2))
        self.etiquetas[cod] = tk.Label(cartao, text=cod, font=(FONTE, 9, "bold"), width=4, bg=APAGADO, fg="white")
        self.etiquetas[cod].grid(row=linha, column=1, padx=4)
        rotulo = tk.Label(cartao, text=nome, font=(FONTE, 9), bg=CARTAO, fg=TEXTO, anchor="w", width=largura)
        rotulo.grid(row=linha, column=2, sticky="w")

    def criar_campo(self, pai, cod, campo):
        caixa = tk.Entry(pai, width=7, justify="right", font=(FONTE, 10), relief="flat",
                         highlightthickness=1, highlightbackground=BORDA, disabledbackground="#f1f4f8")
        self.campos[(cod, campo)] = caixa
        return caixa

    def criar_sobrecorrente(self, pai):
        cartao = self.criar_cartao(pai, "SOBRECORRENTE", 0)
        for campo in COLUNAS:
            titulo, coluna = COLUNAS[campo]
            tk.Label(cartao, text=titulo, font=(FONTE, 8), bg=CARTAO, fg=CINZA).grid(row=1, column=coluna)

        linha = 2
        for cod, nome, campos in SOBRECORRENTE:
            self.criar_funcao(cartao, cod, nome, linha, 30)
            for campo in COLUNAS:
                coluna = COLUNAS[campo][1]
                if campo not in campos:
                    tk.Label(cartao, text="—", bg=CARTAO, fg="#c3cdd8").grid(row=linha, column=coluna)
                elif campo == "curva":
                    moldura = tk.Frame(cartao, bg=CARTAO, padx=1, pady=1)
                    moldura.grid(row=linha, column=coluna, padx=4, pady=3)
                    self.curvas[cod] = ttk.Combobox(moldura, values=list(CURVAS), width=20,
                                                    font=(FONTE, 9), state="readonly")
                    self.curvas[cod].pack()
                    self.campos[(cod, "curva")] = moldura
                else:
                    caixa = self.criar_campo(cartao, cod, campo)
                    caixa.grid(row=linha, column=coluna, padx=4, pady=3, ipady=3)
            linha = linha + 1
        tk.Frame(cartao, bg=CARTAO, height=6).grid(row=20, column=0)

    def criar_tensao(self, pai):
        cartao = self.criar_cartao(pai, "TENSÃO, FREQUÊNCIA E SINCRONISMO", 1)
        linha = 1
        for cod, nome, campos in TENSAO:
            self.criar_funcao(cartao, cod, nome, linha, 24)
            grade = tk.Frame(cartao, bg=CARTAO)
            grade.grid(row=linha, column=3, sticky="w", pady=4)
            coluna = 0
            for campo, titulo, unidade in campos:
                rotulo = tk.Label(grade, text=titulo + " (" + unidade + ")", font=(FONTE, 8), bg=CARTAO, fg=CINZA)
                rotulo.grid(row=0, column=coluna, sticky="w", padx=4)
                caixa = self.criar_campo(grade, cod, campo)
                caixa.grid(row=1, column=coluna, padx=4, ipady=3, sticky="w")
                coluna = coluna + 1
            linha = linha + 1
        tk.Frame(cartao, bg=CARTAO, height=6).grid(row=20, column=0)

    def criar_bloqueio(self, pai):
        cartao = self.criar_cartao(pai, "BLOQUEIO 86", 2)
        aviso = tk.Label(cartao, text="Marcadas: o trip trava o fechamento até o reset. Desmarcadas: o trip abre "
                         "o disjuntor, que pode ser fechado de novo sem reset.", font=(FONTE, 8), bg=CARTAO, fg=CINZA)
        aviso.grid(row=1, column=0, columnspan=8, sticky="w", padx=14)
        quadro = tk.Frame(cartao, bg=CARTAO)
        quadro.grid(row=2, column=0, columnspan=8, sticky="w", padx=14, pady=(6, 12))

        self.trava = {}
        self.caixas_86 = []
        coluna = 0
        for cod in CODIGOS_86:
            self.trava[cod] = tk.BooleanVar(value=True)
            caixa = tk.Checkbutton(quadro, text=cod, variable=self.trava[cod], font=(FONTE, 9, "bold"), bg=CARTAO,
                                   fg=TEXTO, activebackground=CARTAO, selectcolor="white", highlightthickness=0, bd=0)
            caixa.grid(row=0, column=coluna, padx=(0, 10))
            self.caixas_86.append(caixa)
            coluna = coluna + 1

        todas = tk.Button(quadro, text="Todas", command=self.marcar_todas, bg="#dde5ed", fg=TEXTO,
                          font=(FONTE, 8), relief="flat", bd=0, highlightthickness=0, padx=8, pady=2)
        todas.grid(row=0, column=coluna, padx=(8, 6))
        nenhuma = tk.Button(quadro, text="Nenhuma", command=self.desmarcar_todas, bg="#dde5ed", fg=TEXTO,
                            font=(FONTE, 8), relief="flat", bd=0, highlightthickness=0, padx=8, pady=2)
        nenhuma.grid(row=0, column=coluna + 1, padx=(0, 6))
        self.caixas_86.append(todas)
        self.caixas_86.append(nenhuma)

    def criar_comunicacao(self, pai):
        cartao = self.criar_cartao(pai, "COMUNICAÇÃO", 3)
        quadro = tk.Frame(cartao, bg=CARTAO)
        quadro.grid(row=1, column=0, sticky="w", padx=14, pady=(0, 12))

        tk.Label(quadro, text="vMU de linha", font=(FONTE, 9), bg=CARTAO, fg=TEXTO).grid(row=0, column=0, padx=(0, 6))
        self.vmu_linha = tk.Spinbox(quadro, from_=1, to=16, width=4, font=(FONTE, 10), justify="right",
                                    relief="flat", highlightthickness=1, highlightbackground=BORDA)
        self.vmu_linha.delete(0, "end")
        self.vmu_linha.insert(0, "1")
        self.vmu_linha.grid(row=0, column=1, padx=(0, 24), ipady=2)

        tk.Label(quadro, text="vMU de barra", font=(FONTE, 9), bg=CARTAO, fg=TEXTO).grid(row=0, column=2, padx=(0, 6))
        self.vmu_barra = tk.Spinbox(quadro, from_=0, to=16, width=4, font=(FONTE, 10), justify="right",
                                    relief="flat", highlightthickness=1, highlightbackground=BORDA)
        self.vmu_barra.delete(0, "end")
        self.vmu_barra.insert(0, "2")
        self.vmu_barra.grid(row=0, column=3, padx=(0, 24), ipady=2)

        redes = sorted(os.listdir("/sys/class/net"))
        if "lo" in redes:
            redes.remove("lo")
            redes.insert(0, "lo")
        tk.Label(quadro, text="Rede", font=(FONTE, 9), bg=CARTAO, fg=TEXTO).grid(row=0, column=4, padx=(0, 6))
        self.rede = ttk.Combobox(quadro, values=redes, width=10, font=(FONTE, 9))
        if redes:
            self.rede.set(redes[0])
        else:
            self.rede.set("lo")
        self.rede.grid(row=0, column=5)

    #Estado dos campos

    def aplicar_estado(self, cod):
        ativa = self.ativa[cod].get()
        if ativa:
            self.etiquetas[cod].configure(bg=COR_FUNCAO[cod[:2]])
        else:
            self.etiquetas[cod].configure(bg=APAGADO)
        for chave in self.campos:
            if chave[0] != cod:
                continue
            self.marcar_erro(chave, False)
            if chave[1] == "curva":
                if ativa:
                    self.curvas[cod].configure(state="readonly")
                else:
                    self.curvas[cod].configure(state="disabled")
            else:
                if ativa:
                    self.campos[chave].configure(state="normal")
                else:
                    self.campos[chave].configure(state="disabled")

    def marcar_erro(self, chave, erro):
        caixa = self.campos[chave]
        if chave[1] == "curva":
            if erro:
                caixa.configure(bg=VERMELHO)
            else:
                caixa.configure(bg=CARTAO)
        else:
            if erro:
                caixa.configure(highlightbackground=VERMELHO, highlightthickness=2)
            else:
                caixa.configure(highlightbackground=BORDA, highlightthickness=1)

    def marcar_todas(self):
        for cod in CODIGOS_86:
            self.trava[cod].set(True)

    def desmarcar_todas(self):
        for cod in CODIGOS_86:
            self.trava[cod].set(False)

    def atualizar_botoes(self):
        if self.rodando():
            ligado, desligado = "disabled", "normal"
        else:
            ligado, desligado = "normal", "disabled"
        self.botao_rodar.configure(state=ligado)
        self.botao_gerar.configure(state=ligado)
        self.botao_parar.configure(state=desligado)
        self.botao_fechar.configure(state=desligado)
        self.botao_abrir.configure(state=desligado)
        self.vmu_linha.configure(state=ligado)
        self.vmu_barra.configure(state=ligado)
        self.rede.configure(state=ligado)
        for caixa in self.caixas_86:
            caixa.configure(state=ligado)

    #Arquivos

    def ler_ajustes(self, cod):
        caminho = os.path.join(PASTA, "Ajustes_" + cod + ".txt")
        if not os.path.exists(caminho):
            return []
        valores = []
        for texto in open(caminho).read().split():
            valor = ler_numero(texto)
            if valor is not None:
                valores.append(valor)
        return valores

    def gravar_arquivo(self, nome, conteudo):
        caminho = os.path.join(PASTA, nome)
        temporario = caminho + ".tmp"
        with open(temporario, "w") as arquivo:
            arquivo.write(conteudo)
        os.replace(temporario, caminho)

    def carregar_arquivos(self):
        for cod, nome, campos in SOBRECORRENTE:
            valores = self.ler_ajustes(cod)
            if len(valores) > 0 and valores[0] > 0:
                self.ativa[cod].set(True)
                for campo in campos:
                    if campo == "curva":
                        k = valores.pop(0)
                        alfa = valores.pop(0)
                        for nome_curva in CURVAS:
                            k_curva, alfa_curva = CURVAS[nome_curva]
                            if abs(k - k_curva) < 1e-4 and abs(alfa - alfa_curva) < 1e-4:
                                self.curvas[cod].set(nome_curva)
                    elif len(valores) > 0:
                        self.campos[(cod, campo)].insert(0, escrever_numero(valores.pop(0)))
            self.aplicar_estado(cod)

        for cod, nome, campos in TENSAO:
            valores = self.ler_ajustes(cod)
            if cod == "81":
                ativa = len(valores) == 4 and (valores[0] > 0 or valores[2] > 0)
            elif cod == "25":
                ativa = 5 <= len(valores) <= 7 and valores[0] > 0
            else:
                ativa = len(valores) == len(campos) and valores[0] > 0
            if ativa:
                self.ativa[cod].set(True)
                for i in range(min(len(campos), len(valores))):
                    campo = campos[i][0]
                    if (cod == "81" or cod == "25") and valores[i] == 0 and campo != "t":
                        texto = ""
                    else:
                        texto = escrever_numero(valores[i])
                    self.campos[(cod, campo)].insert(0, texto)
            self.aplicar_estado(cod)

        caminho = os.path.join(PASTA, "Ajustes_86.txt")
        if os.path.exists(caminho):
            lista = open(caminho).read().split()
        else:
            lista = ["TODAS"]
        for cod in CODIGOS_86:
            self.trava[cod].set("TODAS" in lista or cod in lista)

        caminho = os.path.join(PASTA, "Origem_SV.txt")
        if os.path.exists(caminho):
            numeros = open(caminho).read().split()
            if len(numeros) >= 1:
                self.vmu_linha.delete(0, "end")
                self.vmu_linha.insert(0, numeros[0])
            if len(numeros) >= 2:
                self.vmu_barra.delete(0, "end")
                self.vmu_barra.insert(0, numeros[1])

    #Conferência dos ajustes

    def conferir(self, erros, cod, campo, titulo, valor, valido, problema):
        if valor is None:
            erros.append(cod + " - " + titulo + ": valor inválido")
            self.marcar_erro((cod, campo), True)
        elif not valido:
            erros.append(cod + " - " + titulo + ": " + problema)
            self.marcar_erro((cod, campo), True)

    def valores_sobrecorrente(self, cod, campos, erros):
        valores = []
        for campo in campos:
            titulo = COLUNAS[campo][0]
            if campo == "curva":
                nome_curva = self.curvas[cod].get()
                if nome_curva in CURVAS:
                    k, alfa = CURVAS[nome_curva]
                    valores.append(k)
                    valores.append(alfa)
                else:
                    erros.append(cod + " - " + titulo + ": escolha a curva")
                    self.marcar_erro((cod, campo), True)
                continue
            valor = ler_numero(self.campos[(cod, campo)].get())
            if campo == "atm":
                valido = True
            else:
                valido = valor is not None and valor > 0
            self.conferir(erros, cod, campo, titulo, valor, valido, "deve ser maior que zero")
            valores.append(valor)
        return valores

    def valores_tensao(self, cod, campos, erros):
        v = {}
        titulos = {}
        for campo, titulo, unidade in campos:
            v[campo] = ler_numero(self.campos[(cod, campo)].get())
            titulos[campo] = titulo + " (" + unidade + ")"

        def maior_que_zero(campo):
            ok = v[campo] is not None and v[campo] > 0
            self.conferir(erros, cod, campo, titulos[campo], v[campo], ok, "deve ser maior que zero")

        def nao_negativo(campo):
            ok = v[campo] is not None and v[campo] >= 0
            self.conferir(erros, cod, campo, titulos[campo], v[campo], ok, "não pode ser negativo")

        if cod == "27" or cod == "59":
            maior_que_zero("pk")
            nao_negativo("t")

        elif cod == "25":
            maior_que_zero("dv")
            maior_que_zero("df")
            ok = v["da"] is not None and 0 < v["da"] <= 180
            self.conferir(erros, cod, "da", titulos["da"], v["da"], ok, "deve ficar entre 0 e 180°")
            nao_negativo("vmin")
            nao_negativo("t")
            if self.campos[(cod, "lm")].get().strip() == "":
                v["lm"] = 0.0
            else:
                nao_negativo("lm")
            if self.campos[(cod, "tmax")].get().strip() == "":
                v["tmax"] = 0.0
            else:
                nao_negativo("tmax")

        elif cod == "81":
            erros_antes = len(erros)
            if self.campos[(cod, "pk_u")].get().strip() == "" or v["pk_u"] == 0:
                v["pk_u"] = 0.0
                v["t_u"] = 0.0
            else:
                ok = v["pk_u"] is not None and 45 <= v["pk_u"] < 60
                self.conferir(erros, cod, "pk_u", titulos["pk_u"], v["pk_u"], ok, "deve ficar entre 45 e 60 Hz")
                nao_negativo("t_u")
            if self.campos[(cod, "pk_o")].get().strip() == "" or v["pk_o"] == 0:
                v["pk_o"] = 0.0
                v["t_o"] = 0.0
            else:
                ok = v["pk_o"] is not None and 60 < v["pk_o"] <= 75
                self.conferir(erros, cod, "pk_o", titulos["pk_o"], v["pk_o"], ok, "deve ficar entre 60 e 75 Hz")
                nao_negativo("t_o")
            if len(erros) == erros_antes and v["pk_u"] == 0 and v["pk_o"] == 0:
                erros.append(cod + " - " + titulos["pk_u"] + ": preencha a 81U, a 81O ou as duas")
                self.marcar_erro((cod, "pk_u"), True)

        valores = []
        for campo, titulo, unidade in campos:
            valores.append(v[campo])
        return valores

    #Botões

    def gerar(self):
        arquivos = {}
        erros = []

        for cod, nome, campos in SOBRECORRENTE:
            for campo in campos:
                self.marcar_erro((cod, campo), False)
            if self.ativa[cod].get():
                arquivos["Ajustes_" + cod + ".txt"] = self.valores_sobrecorrente(cod, campos, erros)
            else:
                quantidade = len(campos)
                if "curva" in campos:
                    quantidade = quantidade + 1
                arquivos["Ajustes_" + cod + ".txt"] = [0.0] * quantidade

        for cod, nome, campos in TENSAO:
            for campo, titulo, unidade in campos:
                self.marcar_erro((cod, campo), False)
            if self.ativa[cod].get():
                arquivos["Ajustes_" + cod + ".txt"] = self.valores_tensao(cod, campos, erros)
            else:
                arquivos["Ajustes_" + cod + ".txt"] = [0.0] * len(campos)

        linha = self.vmu_linha.get().strip()
        barra = self.vmu_barra.get().strip()
        numeros = [str(n) for n in range(1, 17)]
        if linha in numeros and (barra in numeros or barra == "0") and linha != barra:
            self.vmu_linha.configure(highlightbackground=BORDA, highlightthickness=1)
            self.vmu_barra.configure(highlightbackground=BORDA, highlightthickness=1)
        else:
            self.vmu_linha.configure(highlightbackground=VERMELHO, highlightthickness=2)
            self.vmu_barra.configure(highlightbackground=VERMELHO, highlightthickness=2)
            erros.append("vMU de linha de 1 a 16 e vMU de barra de 0 (sem barra) a 16, diferentes")
        if self.ativa["25"].get() and barra == "0":
            self.vmu_barra.configure(highlightbackground=VERMELHO, highlightthickness=2)
            erros.append("Função 25: precisa de uma vMU de barra (diferente de 0)")

        if len(erros) > 0:
            messagebox.showerror("vIED", "Corrija os campos em vermelho:\n\n" + "\n".join(erros), parent=self)
            return False

        for nome_arquivo in arquivos:
            texto = ""
            for valor in arquivos[nome_arquivo]:
                texto = texto + f"{valor:.6f}\n"
            self.gravar_arquivo(nome_arquivo, texto)

        self.gravar_arquivo("Origem_SV.txt", linha + "\n" + barra + "\n")

        marcadas = []
        for cod in CODIGOS_86:
            if self.trava[cod].get():
                marcadas.append(cod)
        if len(marcadas) == len(CODIGOS_86):
            texto = "TODAS\n"
        elif len(marcadas) == 0:
            texto = "0\n"
        else:
            texto = "\n".join(marcadas) + "\n"
        self.gravar_arquivo("Ajustes_86.txt", texto)
        return True

    def rodar(self):
        if not self.gerar():
            return
        rede = self.rede.get().strip()
        if rede == "":
            rede = "lo"

        comandos = []
        executavel = "./vied1"
        for linha in open(os.path.join(PASTA, "vied")).read().splitlines():
            if linha.startswith("./"):
                executavel = linha.split()[0]
            elif linha.strip() != "" and not linha.startswith("#"):
                comandos.append(linha)
        comandos.append("exec stdbuf -oL " + executavel + " " + rede)

        self.processo = subprocess.Popen(["bash", "-e", "-c", "\n".join(comandos)], cwd=PASTA,
                                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                         text=True, errors="replace", start_new_session=True)

        leitura = threading.Thread(target=self.ler_saida, args=(self.processo,), daemon=True)
        leitura.start()
        self.atualizar_botoes()
        self.after(200, self.acompanhar)

    def parar(self):
        processo = self.processo
        self.enviar_sinal(processo, signal.SIGINT)
        self.after(3000, self.enviar_sinal, processo, signal.SIGKILL)

    def resetar(self):
        self.gravar_arquivo("Reset_trip.txt", f"{time.time():.3f}\n")

    def fechar_disjuntor(self):
        self.gravar_arquivo("Comando_disjuntor.txt", "1\n")

    def abrir_disjuntor(self):
        self.gravar_arquivo("Comando_disjuntor.txt", "0\n")

    def sair(self):
        if self.rodando():
            resposta = messagebox.askyesno("vIED", "O vIED ainda está rodando. Encerrar e sair?", parent=self)
            if not resposta:
                return
            self.enviar_sinal(self.processo, signal.SIGKILL)
        self.destroy()

    def tecla_enter(self, evento):
        if not self.rodando():
            self.gerar()

    #Acompanhamento do vIED

    def rodando(self):
        return self.processo is not None and self.processo.poll() is None

    def enviar_sinal(self, processo, sinal):
        if processo is not None and processo.poll() is None:
            try:
                os.killpg(os.getpgid(processo.pid), sinal)
            except OSError:
                pass

    def ler_saida(self, processo):
        bloco = None
        tracos = 0
        for linha in processo.stdout:
            sys.stdout.write(linha)
            sys.stdout.flush()
            texto = CODIGO_TERMINAL.sub("", linha).rstrip()
            if "svID=" in texto:
                bloco = [texto]
                tracos = 0
            elif bloco is not None:
                if texto.startswith(" " * 10) or texto == "-" * 109:
                    continue
                bloco.append(texto)
                if texto == "-" * 53:
                    tracos = tracos + 1
                    if tracos == 4:
                        self.tela = "\n".join(bloco)
                        bloco = None

    def acompanhar(self):
        if self.painel.cget("text") != self.tela:
            self.painel.configure(text=self.tela)
        if self.rodando():
            self.after(200, self.acompanhar)
            return
        self.tela = ""
        self.painel.configure(text="")
        self.atualizar_botoes()
        if self.processo.returncode not in [0, 130, -2, -9, -15, 143]:
            messagebox.showerror("vIED", "A compilação ou o vIED terminou com código "
                                 + str(self.processo.returncode) + ". Veja o terminal.", parent=self)


InterfaceVIED().mainloop()
