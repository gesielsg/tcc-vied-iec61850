/*
 *  server_example_goose.c
 *
 *  This example demonstrates how to use GOOSE publishing, Reporting and the
 *  control model.
 *
 */

#include "iec61850_client.h"
#include "goose_receiver.h"
#include "goose_subscriber.h"
#include "iec61850_server.h"
#include "hal_thread.h" /* for Thread_sleep() */
#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "mms_value.h"
#include "goose_publisher.h"
#include "sv_subscriber.h"
#include <math.h>
#include "static_model.h"
#include <sys/timeb.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <complex.h>
#define MICRO_PER_SECOND 1000000
#define pi 3.14

Thread thread_50, thread_50N, thread_51, thread_51V, thread_51N, thread_67, thread_67N;


/* import IEC 61850 device model created from SCL-File */
extern IedModel iedModel;

bool contador = true;
bool contador10 = true;
bool contador9 = true;
bool contador11 = true;
bool contador7 = true;
bool contador8 = true;
bool contador1 = true;
bool contador2 = true;
bool contador3 = true;
bool contador4 = true;
bool contador5 = true;
bool contador6 = true;
bool contador12 = true;
bool contador13 = true;
bool resposta = true;
bool comando = false;
int curva = 0;
int funcao = 0;

char* svID2;
static int running = 0;
static IedServer iedServer = NULL;
int contadorSV1 = 0;
int contadorSV2 = 0;
int contadorSV3 = 0;
float j = 0;
float SVrms_deltaA = 0;
float SVrms_deltaB = 0;
float SVrms_deltaC = 0;
float SVrms_deltaN = 0;
float SVrms_deltaA1 = 0;
float SVrms_deltaB1 = 0;
float SVrms_deltaC1 = 0;
float SVrms_deltaN1 = 0;
float max_corrente_a = 0;
float max_corrente_b = 0;
float max_corrente_c = 0;
float max_corrente_n = 0;
float max_tensao_a = 0;
float max_tensao_b = 0;
float max_tensao_c = 0;
float max_tensao_n = 0;
static float corrente_primarioA = 0;
static float corrente_primarioB = 0;
static float corrente_primarioC = 0;
static float corrente_primarioN = 0;
static float tensao_primarioA = 0;
static float tensao_primarioB = 0;
static float tensao_primarioC = 0;
static float tensao_primarioN = 0;
float teste[80];
static float K_51, K_51N;
static float K_51V;
static float K_67, K_67N;
static float alfa_51, alfa_51N;
static float alfa_51V;
static float alfa_67, alfa_67N;
static float M1_51A, M2_51B, M3_51C, a, t, t1, t2, B = 1;
static float M1_51V_A, M2_51V_B, M3_51V_C;
static float M1_67A, M2_67B, M3_67C;
static float M1_50N, M1_51N, M1_67N;
static float act_51A, act_51B, act_51C, act_51N;
static float act_51V_A, act_51V_B, act_51V_C;
static float act_67A, act_67B, act_67C, act_67N;
static bool enable_51A = true;
static bool enable_51B = true;
static bool enable_51C = true; 
static bool enable_51V_A = true;
static bool enable_51V_B = true;
static bool enable_51V_C = true;
static bool enable_51N = true; 
static bool enable_67A = true;
static bool enable_67B = true;
static bool enable_67C = true; 
static bool enable_67N = true;
struct timeval start_51A, start_51B, start_51C, start_51N;
struct timeval stop_51A, stop_51B, stop_51C, stop_51N;
struct timeval start_51V_A, start_51V_B, start_51V_C, start_51V_N;
struct timeval stop_51V_A, stop_51V_B, stop_51V_C, stop_51V_N;
struct timeval start_67A, start_67B, start_67C, start_67N;
struct timeval stop_67A, stop_67B, stop_67C, stop_67N;
struct timeval start_50BF;
struct timeval stop_50BF;
static float ang1, ang2, ang3, ang4, ang5, ang6, ang7, ang8;
static float time_51A, time_51B, time_51C, time_51N, time_50BF;
static float time_51V_A, time_51V_B, time_51V_C, time_51V_N;
static float time_67A, time_67B, time_67C, time_67N;
static float ime_diff = 0, ime_diff1 = 0, ime_diff2 = 0;
double an[8], ar[6], br[6], teta, teta1, teta2, torque, torque1, torque2, tetaN, torqueN;
double complex yr[6], Vbc, aVbc, mVbc,Vca, aVca, mVca, Vab, aVab, mVab;

static int funcoes, curva_51, curva_51V, curva_51N, curva_67, curva_67N;
static float pick_up_50, pick_up_50N, pick_up_51, pick_up_51V, pick_up_51N, pick_up_67, pick_up_67N, atm_67, atm_67N;
static float dial_51, dial_51V, dial_51N, dial_67, dial_67N, tensao_51V;

#define TRACOS "-------------------------------------------------------------------------------------------------------------\n"

//Variáveis da função 81
static bool enable_81U = true, trip_81U = false, indicacao_81U = false;
static bool enable_81O = true, trip_81O = false, indicacao_81O = false;
struct timeval start_81U, stop_81U, start_81O, stop_81O;
static float tempo_decorrido_81U, tempo_decorrido_81O;

//Variáveis da função 27
static bool enable_27 = true, trip_27 = false, indicacao_27 = false;
static bool fase_27A = false, fase_27B = false, fase_27C = false;
struct timeval start_27, stop_27;
static float tempo_decorrido_27;

//Variáveis da função 59
static bool enable_59 = true, trip_59 = false, indicacao_59 = false;
static bool fase_59A = false, fase_59B = false, fase_59C = false;
struct timeval start_59, stop_59;
static float tempo_decorrido_59;

//Variáveis da medição de frequência da linha
static double tensao_anterior_linha = 0, cruzamento_anterior_linha = -1;
static double contador_anterior_linha = 0, posicao_cruzamento_linha = 0;
static long contador_amostras_linha = 0, amostra_ultimo_cruzamento_linha = 0;
static float frequencia_linha = 0;
static bool frequencia_valida_linha = false;

//Variáveis da medição de frequência da barra
static double tensao_anterior_barra = 0, cruzamento_anterior_barra = -1;
static double contador_anterior_barra = 0, posicao_cruzamento_barra = 0;
static long contador_amostras_barra = 0, amostra_ultimo_cruzamento_barra = 0;
static float frequencia_barra = 0;
static bool frequencia_valida_barra = false;

Thread thread_81, thread_27, thread_59, thread_25, thread_reset, thread_86;
static float pick_up_81U, tempo_81U, pick_up_81O, tempo_81O;
static float pick_up_27, tempo_27, pick_up_59, tempo_59;
static bool tensao_medida = false;

static float dif_tensao_max_25, dif_freq_max_25, dif_ang_max_25, tensao_min_25, tempo_25, linha_morta_25;
static float tempo_max_25 = 0;
static float tensao_barra_25 = 0, dif_tensao_25 = 0, dif_freq_25 = 0, dif_ang_25 = 0;
static double soma_quadrados_barra_25 = 0;
static int contador_rms_barra_25 = 0;
static long amostras_sem_barra_25 = 0;
static bool enable_25 = true, liberado_25 = false, liberado_linha_morta_25 = false;
static char funcoes_86[100] = " TODAS ";
static const char *motivo_recusa = "";
struct timeval start_25, stop_25;
static float tempo_decorrido_25;
static bool pedido_fechar_25 = false, falha_sincronismo_25 = false;
struct timeval start_pedido_25, stop_pedido_25;
static float tempo_pedido_25;

void sigint_handler(int signalId)
{
	running = 0;
}

void funcao_50BF()
{
    if (contador9 == true)
    {
        gettimeofday(&start_50BF, NULL);
        contador9 = false;
    }
    gettimeofday(&stop_50BF, NULL);
    time_50BF = (float)(stop_50BF.tv_sec - start_50BF.tv_sec);
    time_50BF += (stop_50BF.tv_usec - start_50BF.tv_usec) / (float)MICRO_PER_SECOND;
    if ((time_50BF) >= 0.250)
    {
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_BFR1RBRF1_OpEx_general, true);
    }
}

void funcao_50()
{
    while (1)
    {
        uint64_t y2 = Hal_getTimeInMs();

        if (corrente_primarioA > pick_up_50)
        {
            printf("-------------------------------------------------------------------------------------------------------------\n");
            printf("                         ATUAR FUNÇÃO 50: SOBRECORRENTE INSTANTÂNEA FASE A                                   \n");
            printf("-------------------------------------------------------------------------------------------------------------\n");
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind04_stVal, true);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind04_t, y2);
            IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_t, y2);
        }
        if (corrente_primarioB > pick_up_50)
        {
            printf("-------------------------------------------------------------------------------------------------------------\n");
            printf("                         ATUAR FUNÇÃO 50: SOBRECORRENTE INSTANTÂNEA FASE B                                   \n");
            printf("-------------------------------------------------------------------------------------------------------------\n");
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind05_stVal, true);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
        if (corrente_primarioC > pick_up_50)
        {
            printf("-------------------------------------------------------------------------------------------------------------\n");
            printf("                         ATUAR FUNÇÃO 50: SOBRECORRENTE INSTANTÂNEA FASE C                                   \n");
            printf("-------------------------------------------------------------------------------------------------------------\n");
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind06_stVal, true);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
        if ((corrente_primarioA > pick_up_50) || (corrente_primarioB > pick_up_50) || (corrente_primarioC > pick_up_50))
        {
            funcao_50BF();
        }
        else if ((pick_up_50N == 0) || (corrente_primarioN < pick_up_50N))
            contador9 = true;
        Thread_sleep(17);
    }
}

void funcao_50N()
{
    while(1){
    if ((corrente_primarioN) >= pick_up_50N)
    {
        printf("-------------------------------------------------------------------------------------------------------------\n");
        printf("                       ATUAR FUNÇÃO 50N: SOBRECORRENTE TEMPORIZADA DE NEUTRO                                 \n");
        printf("-------------------------------------------------------------------------------------------------------------\n");
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind14_stVal, true);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        funcao_50BF();
    }
    else if ((pick_up_50 == 0) || ((corrente_primarioA <= pick_up_50) && (corrente_primarioB <= pick_up_50) && (corrente_primarioC <= pick_up_50)))
        contador9 = true;
    Thread_sleep(17);
    }
}

void funcao_51()
{
    int funcao = 1;
    while(1){
    M1_51A = corrente_primarioA / pick_up_51;
    act_51A = (dial_51 * (K_51 / ((pow(M1_51A, alfa_51)) - B)));

    M2_51B = corrente_primarioB / pick_up_51;
    act_51B = (dial_51 * (K_51 / ((pow(M2_51B, alfa_51)) - B)));

    M3_51C = corrente_primarioC / pick_up_51;
    act_51C = (dial_51 * (K_51 / ((pow(M3_51C, alfa_51)) - B)));

    if (act_51A > 0)
    {
        if (enable_51A == true)
        {
            gettimeofday(&start_51A, NULL);
            enable_51A = false;
        }
        gettimeofday(&stop_51A, NULL);
        time_51A = (float)(stop_51A.tv_sec - start_51A.tv_sec);
        time_51A += (stop_51A.tv_usec - start_51A.tv_usec) / (float)MICRO_PER_SECOND;
        if ((time_51A) >= act_51A)
        {
            if (funcao == 1)
            {
                // IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_ATPTOC20_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind20_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                              ATUAR FUNÇÃO 51: SOBRECORRENTE TEMPORIZADA FASE A                              \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            else
            {
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind01_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                   ATUAR FUNÇÃO 51V: SOBRECORRENTE TEMPORIZADA COM RESTRIÇÃO DE TENSÃO FASE A                \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
    }
    else enable_51A = true;
    if (act_51B > 0)
    {
        if (enable_51B == true)
        {
            gettimeofday(&start_51B, NULL);
            enable_51B = false;
        }
        gettimeofday(&stop_51B, NULL);
        time_51B = (float)(stop_51B.tv_sec - start_51B.tv_sec);
        time_51B += (stop_51B.tv_usec - start_51B.tv_usec) / (float)MICRO_PER_SECOND;
        if ((time_51B) >= act_51B)
        {
            if (funcao == 1)
            {
                // IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_BTPTOC21_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind21_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                              ATUAR FUNÇÃO 51: SOBRECORRENTE TEMPORIZADA FASE B                              \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            else
            {
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind02_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                   ATUAR FUNÇÃO 51V: SOBRECORRENTE TEMPORIZADA COM RESTRIÇÃO DE TENSÃO FASE B                \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
    }
    else enable_51B = true;
    if (act_51C > 0)
    {
        if (enable_51C == true)
        {
            gettimeofday(&start_51C, NULL);
            enable_51C = false;
        }
        gettimeofday(&stop_51C, NULL);
        time_51C = (float)(stop_51C.tv_sec - start_51C.tv_sec);
        time_51C += (stop_51C.tv_usec - start_51C.tv_usec) / (float)MICRO_PER_SECOND;
        if ((time_51C) >= act_51C)
        {
            if (funcao == 1)
            {
                // IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_CTPTOC22_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind22_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                              ATUAR FUNÇÃO 51: SOBRECORRENTE TEMPORIZADA FASE C                              \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            else
            {
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind03_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                   ATUAR FUNÇÃO 51V: SOBRECORRENTE TEMPORIZADA COM RESTRIÇÃO DE TENSÃO FASE C                \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
    }
    else enable_51C = true;
    Thread_sleep(17);}
}

void funcao_51V()
{
    int funcao = 2;
    while(1){
    j = tensao_primarioA / tensao_51V;

    M1_51V_A = corrente_primarioA / (j * pick_up_51V);
    act_51V_A = (dial_51V * (K_51V / ((pow(M1_51V_A, alfa_51V)) - B)));

    M2_51V_B = corrente_primarioB / (j * pick_up_51V);
    act_51V_B = (dial_51V * (K_51V / ((pow(M2_51V_B, alfa_51V)) - B)));

    M3_51V_C = corrente_primarioC / (j * pick_up_51V);
    act_51V_C = (dial_51V * (K_51V / ((pow(M3_51V_C, alfa_51V)) - B)));

    if (act_51V_A > 0)
    {
        if (enable_51V_A == true)
        {
            gettimeofday(&start_51V_A, NULL);
            enable_51V_A = false;
        }
        gettimeofday(&stop_51V_A, NULL);
        time_51V_A = (float)(stop_51V_A.tv_sec - start_51V_A.tv_sec);
        time_51V_A += (stop_51V_A.tv_usec - start_51V_A.tv_usec) / (float)MICRO_PER_SECOND;
        if ((time_51V_A) >= act_51V_A)
        {
            if (funcao == 1)
            {
                // IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_ATPTOC20_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind20_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                              ATUAR FUNÇÃO 51: SOBRECORRENTE TEMPORIZADA FASE A                              \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            else
            {
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind01_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                   ATUAR FUNÇÃO 51V: SOBRECORRENTE TEMPORIZADA COM RESTRIÇÃO DE TENSÃO FASE A                \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
    }
    else enable_51V_A = true;
    if (act_51V_B > 0)
    {
        if (enable_51V_B == true)
        {
            gettimeofday(&start_51V_B, NULL);
            enable_51V_B = false;
        }
        gettimeofday(&stop_51V_B, NULL);
        time_51V_B = (float)(stop_51V_B.tv_sec - start_51V_B.tv_sec);
        time_51V_B += (stop_51V_B.tv_usec - start_51V_B.tv_usec) / (float)MICRO_PER_SECOND;
        if ((time_51V_B) >= act_51V_B)
        {
            if (funcao == 1)
            {
                // IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_BTPTOC21_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind21_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                              ATUAR FUNÇÃO 51: SOBRECORRENTE TEMPORIZADA FASE B                              \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            else
            {
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind02_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                   ATUAR FUNÇÃO 51V: SOBRECORRENTE TEMPORIZADA COM RESTRIÇÃO DE TENSÃO FASE B                \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
    }
    else enable_51V_B = true;
    if (act_51V_C > 0)
    {
        if (enable_51V_C == true)
        {
            gettimeofday(&start_51V_C, NULL);
            enable_51V_C = false;
        }
        gettimeofday(&stop_51V_C, NULL);
        time_51V_C = (float)(stop_51V_C.tv_sec - start_51V_C.tv_sec);
        time_51V_C += (stop_51V_C.tv_usec - start_51V_C.tv_usec) / (float)MICRO_PER_SECOND;
        if ((time_51V_C) >= act_51V_C)
        {
            if (funcao == 1)
            {
                // IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_CTPTOC22_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind22_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                              ATUAR FUNÇÃO 51: SOBRECORRENTE TEMPORIZADA FASE C                              \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            else
            {
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind03_stVal, true);
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                   ATUAR FUNÇÃO 51V: SOBRECORRENTE TEMPORIZADA COM RESTRIÇÃO DE TENSÃO FASE C                \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
            }
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
    }
    else enable_51V_C = true;
    Thread_sleep(17);}
}

void funcao_51N()
{
    while(1){
    M1_51N = corrente_primarioN / (pick_up_51N);
    act_51N = (dial_51N * (K_51N / ((pow(M1_51N, alfa_51N)) - B)));

    if (act_51N > 0)
    {
        if (enable_51N == true)
        {
            gettimeofday(&start_51N, NULL);
            enable_51N = false;
        }
        gettimeofday(&stop_51N, NULL);
        time_51N = (float)(stop_51N.tv_sec - start_51N.tv_sec);
        time_51N += (stop_51N.tv_usec - start_51N.tv_usec) / (float)MICRO_PER_SECOND;
        if ((time_51N) >= act_51N)
        {
            printf("-------------------------------------------------------------------------------------------------------------\n");
            printf("                       ATUAR FUNÇÃO 51N: SOBRECORRENTE TEMPORIZADA DE NEUTRO                                 \n");
            printf("-------------------------------------------------------------------------------------------------------------\n");
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind13_stVal, true);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
        }
    }
    else enable_51N = true;
    Thread_sleep(17);}
}

void funcao_67()
{
    while(1){
    ar[0] = max_tensao_a * cos(an[0]);
    br[0] = max_tensao_a * sin(an[0]);
    ar[1] = max_tensao_b * cos(an[1]);
    br[1] = max_tensao_b * sin(an[1]);
    ar[2] = max_tensao_c * cos(an[2]);
    br[2] = max_tensao_c * sin(an[2]);
    ar[3] = max_corrente_a * cos(an[3]);
    br[3] = max_corrente_a * sin(an[3]);
    ar[4] = max_corrente_b * cos(an[4]);
    br[4] = max_corrente_b * sin(an[4]);
    ar[5] = max_corrente_c * cos(an[5]);
    br[5] = max_corrente_c * sin(an[5]);
    yr[0] = ar[0] + br[0] * I;
    yr[1] = ar[1] + br[1] * I;
    yr[2] = ar[2] + br[2] * I;
    yr[3] = ar[3] + br[3] * I;
    yr[4] = ar[4] + br[4] * I;
    yr[5] = ar[5] + br[5] * I;

    Vbc = yr[1] - yr[2];
    Vca = yr[2] - yr[0];
    Vab = yr[0] - yr[1];
    aVbc = atan(cimag(Vbc) / creal(Vbc));
    aVca = atan(cimag(Vca) / creal(Vca));
    aVab = atan(cimag(Vab) / creal(Vab));
    mVbc = sqrt(pow(creal(Vbc), 2) + pow(cimag(Vbc), 2));
    mVca = sqrt(pow(creal(Vca), 2) + pow(cimag(Vca), 2));
    mVab = sqrt(pow(creal(Vab), 2) + pow(cimag(Vab), 2));
    teta = an[3] - aVbc;
    teta1 = an[4] - aVca;
    teta2 = an[5] - aVab;
    torque = max_corrente_a * mVbc * cos((atm_67 - teta) * M_PI / 180);
    torque1 = max_corrente_b * mVca * cos((atm_67 - teta1) * M_PI / 180);
    torque2 = max_corrente_c * mVab * cos((atm_67 - teta2) * M_PI / 180);

    if (torque > 0)
    {
        M1_67A = corrente_primarioA / (pick_up_67);
        act_67A = (dial_67 * (K_67 / ((pow(M1_67A, alfa_67)) - B)));
        if (act_67A > 0)
        {
            if (enable_67A == true)
            {
                gettimeofday(&start_67A, NULL);
                enable_67A = false;
            }
            gettimeofday(&stop_67A, NULL);
            time_67A = (float)(stop_67A.tv_sec - start_67A.tv_sec);
            time_67A += (stop_67A.tv_usec - start_67A.tv_usec) / (float)MICRO_PER_SECOND;
            if ((time_67A) >= act_67A)
            {
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                         ATUAR FUNÇÃO 67: SOBRECORRENTE DIRECIONAL TEMPORIZADA FASE A                        \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind07_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else enable_67A = true;
    }
    else enable_67A = true;

    if (torque1 > 0)
    {
        M2_67B = corrente_primarioB / (pick_up_67);
        act_67B = (dial_67 * (K_67 / ((pow(M2_67B, alfa_67)) - B)));
        if (act_67B > 0)
        {
            if (enable_67B == true)
            {
                gettimeofday(&start_67B, NULL);
                enable_67B = false;
            }
            gettimeofday(&stop_67B, NULL);
            time_67B = (float)(stop_67B.tv_sec - start_67B.tv_sec);
            time_67B += (stop_67B.tv_usec - start_67B.tv_usec) / (float)MICRO_PER_SECOND;
            if ((time_67B) >= act_67B)
            {
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                         ATUAR FUNÇÃO 67: SOBRECORRENTE DIRECIONAL TEMPORIZADA FASE B                        \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind08_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else enable_67B = true;
    }
    else enable_67B = true;

    if (torque2 > 0)
    {
        M3_67C = corrente_primarioC / (pick_up_67);
        act_67C = (dial_67 * (K_67 / ((pow(M3_67C, alfa_67)) - B)));
        if (act_67C > 0)
        {
            if (enable_67C == true)
            {
                gettimeofday(&start_67C, NULL);
                enable_67C = false;
            }
            gettimeofday(&stop_67C, NULL);
            time_67C = (float)(stop_67C.tv_sec - start_67C.tv_sec);
            time_67C += (stop_67C.tv_usec - start_67C.tv_usec) / (float)MICRO_PER_SECOND;
            if ((time_67C) >= act_67C)
            {
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                         ATUAR FUNÇÃO 67: SOBRECORRENTE DIRECIONAL TEMPORIZADA FASE C                        \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind09_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else enable_67C = true;
    }
    else enable_67C = true;
    Thread_sleep(17);}
}

void funcao_67N()
{
    while(1){
    if (tensao_primarioN > (tensao_51V / 10))
    {
        tetaN = an[7] - (an[6]);
        torqueN = max_tensao_n * max_corrente_n * cos((atm_67N - tetaN) * pi / 180);
    }

    if (torqueN > 0)
    {
        M1_67N = corrente_primarioN / (pick_up_67N);
        act_67N = (dial_67N * (K_67N / ((pow(M1_67N, alfa_67N)) - B)));
        if (act_67N > 0)
        {
            if (enable_67N == true)
            {
                gettimeofday(&start_67N, NULL);
                enable_67N = false;
            }
            gettimeofday(&stop_67N, NULL);
            time_67N = (float)(stop_67N.tv_sec - start_67N.tv_sec);
            time_67N += (stop_67N.tv_usec - start_67N.tv_usec) / (float)MICRO_PER_SECOND;
            if ((time_67N) >= act_67N)
            {
                printf("-------------------------------------------------------------------------------------------------------------\n");
                printf("                       ATUAR FUNÇÃO 67N: DIRECIONAL DE SOBRECORRENTE TEMPORIZADA DE NEUTRO                   \n");
                printf("-------------------------------------------------------------------------------------------------------------\n");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind12_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else enable_67N = true;
    }
    else enable_67N = true;
    Thread_sleep(17);}
}


//Funções auxiliares
static void aviso(const char *prefixo, const char *texto)
{
    printf(TRACOS);
    printf("                              %s%s\n", prefixo, texto);
    printf(TRACOS);
}

static void medir_frequencia_linha(double tensao, int contador)
{
    if ((tensao_anterior_linha < 0) && (tensao >= 0))
    {
        double fracao = -tensao_anterior_linha / (tensao - tensao_anterior_linha);
        double cruzamento = (contador_amostras_linha - 1) + fracao;
        if (cruzamento_anterior_linha >= 0)
        {
            double frequencia_calculada = 4800.0 / (cruzamento - cruzamento_anterior_linha);
            if ((frequencia_calculada > 45) && (frequencia_calculada < 75))
            {
                frequencia_linha = frequencia_calculada;
                frequencia_valida_linha = true;
            }
        }
        cruzamento_anterior_linha = cruzamento;
        amostra_ultimo_cruzamento_linha = contador_amostras_linha;
        // posicao do cruzamento dentro do segundo, em amostras (smpCnt de 0 a 4799)
        double intervalo = fmod(contador - contador_anterior_linha + 4800, 4800);
        posicao_cruzamento_linha = fmod(contador_anterior_linha + fracao * intervalo, 4800);
    }
    if ((contador_amostras_linha - amostra_ultimo_cruzamento_linha) > 200)
        frequencia_valida_linha = false;
    tensao_anterior_linha = tensao;
    contador_anterior_linha = contador;
    contador_amostras_linha++;
}

static void medir_frequencia_barra(double tensao, int contador)
{
    if ((tensao_anterior_barra < 0) && (tensao >= 0))
    {
        double fracao = -tensao_anterior_barra / (tensao - tensao_anterior_barra);
        double cruzamento = (contador_amostras_barra - 1) + fracao;
        if (cruzamento_anterior_barra >= 0)
        {
            double frequencia_calculada = 4800.0 / (cruzamento - cruzamento_anterior_barra);
            if ((frequencia_calculada > 45) && (frequencia_calculada < 75))
            {
                frequencia_barra = frequencia_calculada;
                frequencia_valida_barra = true;
            }
        }
        cruzamento_anterior_barra = cruzamento;
        amostra_ultimo_cruzamento_barra = contador_amostras_barra;
        // posicao do cruzamento dentro do segundo, em amostras (smpCnt de 0 a 4799)
        double intervalo = fmod(contador - contador_anterior_barra + 4800, 4800);
        posicao_cruzamento_barra = fmod(contador_anterior_barra + fracao * intervalo, 4800);
    }
    if ((contador_amostras_barra - amostra_ultimo_cruzamento_barra) > 200)
        frequencia_valida_barra = false;
    tensao_anterior_barra = tensao;
    contador_anterior_barra = contador;
    contador_amostras_barra++;
}

static bool disjuntor_aberto()
{
    return Dbpos_fromMmsValue(IedServer_getAttributeValue(iedServer, IEDMODEL_PRO_BK1XCBR1_Pos_stVal)) == DBPOS_OFF;
}


//Função 81
void funcao_81()
{
    while(1){
    if (frequencia_valida_linha == true)
    {
        //81U: subfrequência
        if ((pick_up_81U > 0) && (frequencia_linha < pick_up_81U))
        {
            if (enable_81U == true)
            {
                gettimeofday(&start_81U, NULL);
                enable_81U = false;
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D1TPTOF1_Str_general, true);
            }
            gettimeofday(&stop_81U, NULL);
            tempo_decorrido_81U = (float)(stop_81U.tv_sec - start_81U.tv_sec);
            tempo_decorrido_81U += (stop_81U.tv_usec - start_81U.tv_usec) / (float)MICRO_PER_SECOND;
            if ((tempo_decorrido_81U >= tempo_81U) && (trip_81U == false))
            {
                trip_81U = true;
                indicacao_81U = true;
                aviso("ATUAR FUNÇÃO ", "81U: SUBFREQUÊNCIA");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D1TPTOF1_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind17_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else if (enable_81U == false)
        {
            enable_81U = true;
            trip_81U = false;
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D1TPTOF1_Str_general, false);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D1TPTOF1_Op_general, false);
        }

        //81O: sobrefrequência
        if ((pick_up_81O > 0) && (frequencia_linha > pick_up_81O))
        {
            if (enable_81O == true)
            {
                gettimeofday(&start_81O, NULL);
                enable_81O = false;
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D2TPTOF2_Str_general, true);
            }
            gettimeofday(&stop_81O, NULL);
            tempo_decorrido_81O = (float)(stop_81O.tv_sec - start_81O.tv_sec);
            tempo_decorrido_81O += (stop_81O.tv_usec - start_81O.tv_usec) / (float)MICRO_PER_SECOND;
            if ((tempo_decorrido_81O >= tempo_81O) && (trip_81O == false))
            {
                trip_81O = true;
                indicacao_81O = true;
                aviso("ATUAR FUNÇÃO ", "81O: SOBREFREQUÊNCIA");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D2TPTOF2_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind18_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else if (enable_81O == false)
        {
            enable_81O = true;
            trip_81O = false;
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D2TPTOF2_Str_general, false);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_D2TPTOF2_Op_general, false);
        }
    }
    Thread_sleep(17);
    }
}


//Função 27
void funcao_27()
{
    while(1){
    if (tensao_medida == true)
    {
        bool fase_a = (tensao_primarioA < pick_up_27);
        bool fase_b = (tensao_primarioB < pick_up_27);
        bool fase_c = (tensao_primarioC < pick_up_27);
        if ((disjuntor_aberto() == false) && (fase_a || fase_b || fase_c))
        {
            if (enable_27 == true)
            {
                gettimeofday(&start_27, NULL);
                enable_27 = false;
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTUV1_Str_general, true);
            }
            gettimeofday(&stop_27, NULL);
            tempo_decorrido_27 = (float)(stop_27.tv_sec - start_27.tv_sec);
            tempo_decorrido_27 += (stop_27.tv_usec - start_27.tv_usec) / (float)MICRO_PER_SECOND;
            if ((tempo_decorrido_27 >= tempo_27) && (trip_27 == false))
            {
                trip_27 = true;
                indicacao_27 = true;
                fase_27A = fase_a;
                fase_27B = fase_b;
                fase_27C = fase_c;
                aviso("ATUAR FUNÇÃO ", "27: SUBTENSÃO");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind23_stVal, fase_a);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind24_stVal, fase_b);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind25_stVal, fase_c);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTUV1_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind15_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else if (enable_27 == false)
        {
            enable_27 = true;
            trip_27 = false;
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTUV1_Str_general, false);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTUV1_Op_general, false);
        }
    }
    Thread_sleep(17);
    }
}


//Função 59
void funcao_59()
{
    while(1){
    if (tensao_medida == true)
    {
        bool fase_a = (tensao_primarioA > pick_up_59);
        bool fase_b = (tensao_primarioB > pick_up_59);
        bool fase_c = (tensao_primarioC > pick_up_59);
        if (fase_a || fase_b || fase_c)
        {
            if (enable_59 == true)
            {
                gettimeofday(&start_59, NULL);
                enable_59 = false;
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTOV1_Str_general, true);
            }
            gettimeofday(&stop_59, NULL);
            tempo_decorrido_59 = (float)(stop_59.tv_sec - start_59.tv_sec);
            tempo_decorrido_59 += (stop_59.tv_usec - start_59.tv_usec) / (float)MICRO_PER_SECOND;
            if ((tempo_decorrido_59 >= tempo_59) && (trip_59 == false))
            {
                trip_59 = true;
                indicacao_59 = true;
                fase_59A = fase_a;
                fase_59B = fase_b;
                fase_59C = fase_c;
                aviso("ATUAR FUNÇÃO ", "59: SOBRETENSÃO");
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind26_stVal, fase_a);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind27_stVal, fase_b);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind28_stVal, fase_c);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTOV1_Op_general, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind16_stVal, true);
                IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, true);
            }
        }
        else if (enable_59 == false)
        {
            enable_59 = true;
            trip_59 = false;
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTOV1_Str_general, false);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_P1TPTOV1_Op_general, false);
        }
    }
    Thread_sleep(17);
    }
}


//Função 86
static bool no_86(const char *codigo)
{
    char busca[16];
    sprintf(busca, " %s ", codigo);
    return (strstr(funcoes_86, " TODAS ") != NULL) || (strstr(funcoes_86, busca) != NULL);
}

static bool atuou(DataAttribute *indicacao)
{
    return IedServer_getBooleanAttributeValue(iedServer, indicacao);
}

static bool bloqueio_86()
{
    if ((atuou(IEDMODEL_ANN_SVGGIO3_Ind04_stVal) || atuou(IEDMODEL_ANN_SVGGIO3_Ind05_stVal) ||
         atuou(IEDMODEL_ANN_SVGGIO3_Ind06_stVal)) && no_86("50"))
        return true;
    if (atuou(IEDMODEL_ANN_SVGGIO3_Ind14_stVal) && no_86("50N"))
        return true;
    if ((atuou(IEDMODEL_ANN_SVGGIO3_Ind20_stVal) || atuou(IEDMODEL_ANN_SVGGIO3_Ind21_stVal) ||
         atuou(IEDMODEL_ANN_SVGGIO3_Ind22_stVal)) && no_86("51"))
        return true;
    if ((atuou(IEDMODEL_ANN_SVGGIO3_Ind01_stVal) || atuou(IEDMODEL_ANN_SVGGIO3_Ind02_stVal) ||
         atuou(IEDMODEL_ANN_SVGGIO3_Ind03_stVal)) && no_86("51V"))
        return true;
    if (atuou(IEDMODEL_ANN_SVGGIO3_Ind13_stVal) && no_86("51N"))
        return true;
    if ((atuou(IEDMODEL_ANN_SVGGIO3_Ind07_stVal) || atuou(IEDMODEL_ANN_SVGGIO3_Ind08_stVal) ||
         atuou(IEDMODEL_ANN_SVGGIO3_Ind09_stVal)) && no_86("67"))
        return true;
    if (atuou(IEDMODEL_ANN_SVGGIO3_Ind12_stVal) && no_86("67N"))
        return true;
    if ((indicacao_81U == true) && no_86("81U"))
        return true;
    if ((indicacao_81O == true) && no_86("81O"))
        return true;
    if ((indicacao_27 == true) && no_86("27"))
        return true;
    if ((indicacao_59 == true) && no_86("59"))
        return true;
    return false;
}


//Bloqueio do fechamento (86 e 25)
static bool fechamento_bloqueado()
{
    if (bloqueio_86() == true)
    {
        aviso("BLOQUEIO 86: ", "COMANDO DE FECHAR RECUSADO (AGUARDANDO RESET DO TRIP)");
        motivo_recusa = "BLOQUEIO 86 (AGUARDANDO RESET DO TRIP)";
        return true;
    }
    if (falha_sincronismo_25 == true)
    {
        aviso("FUNÇÃO 25: ", "COMANDO DE FECHAR RECUSADO (FALHA DE SINCRONISMO, AGUARDANDO RESET)");
        motivo_recusa = "FUNCAO 25 (FALHA DE SINCRONISMO, AGUARDANDO RESET)";
        return true;
    }
    if ((dif_tensao_max_25 > 0) && (liberado_25 == false))
    {
        aviso("FUNÇÃO 25: ", "COMANDO DE FECHAR BLOQUEADO (SEM SINCRONISMO)");
        motivo_recusa = "FUNCAO 25 (SEM SINCRONISMO)";
        return true;
    }
    motivo_recusa = "";
    return false;
}


static void fechar_disjuntor()
{
    aviso("", "COMANDO DE FECHAR O DISJUNTOR");
    IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_stVal, true);
    IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_stVal, false);
}

//Tempo máximo de tentativa de sincronismo (25)
static bool iniciar_espera_25()
{
    if ((tempo_max_25 > 0) && (dif_tensao_max_25 > 0) && (liberado_25 == false) &&
        (bloqueio_86() == false) && (falha_sincronismo_25 == false))
    {
        pedido_fechar_25 = true;
        gettimeofday(&start_pedido_25, NULL);
        motivo_recusa = "";
        aviso("FUNÇÃO 25: ", "COMANDO DE FECHAR AGUARDANDO SINCRONISMO");
        return true;
    }
    return false;
}

static void esperar_sincronismo_25()
{
    gettimeofday(&stop_pedido_25, NULL);
    tempo_pedido_25 = (float)(stop_pedido_25.tv_sec - start_pedido_25.tv_sec);
    tempo_pedido_25 += (stop_pedido_25.tv_usec - start_pedido_25.tv_usec) / (float)MICRO_PER_SECOND;
    if (atuou(IEDMODEL_PRO_TRIPPTRC1_Tr_general) == true)
    {
        pedido_fechar_25 = false;
        aviso("FUNÇÃO 25: ", "TRIP ATIVO - COMANDO DE FECHAR CANCELADO");
        motivo_recusa = "FUNCAO 25 (TRIP DURANTE A ESPERA)";
    }
    else if (liberado_25 == true)
    {
        pedido_fechar_25 = false;
        motivo_recusa = "";
        fechar_disjuntor();
    }
    else if (tempo_pedido_25 >= tempo_max_25)
    {
        pedido_fechar_25 = false;
        falha_sincronismo_25 = true;
        aviso("FUNÇÃO 25: ", "FALHA DE SINCRONISMO - FECHAMENTO TRAVADO ATE O RESET");
        motivo_recusa = "FUNCAO 25 (FALHA DE SINCRONISMO, AGUARDANDO RESET)";
    }
}


//Reset do trip
void funcao_reset_trip()
{
    struct stat info_arquivo;
    time_t data_reset = 0, data_comando = 0;
    long data_reset_ns = 0, data_comando_ns = 0;
    if (stat("Reset_trip.txt", &info_arquivo) == 0) {
        data_reset = info_arquivo.st_mtime;
        data_reset_ns = info_arquivo.st_mtim.tv_nsec;
    }
    if (stat("Comando_disjuntor.txt", &info_arquivo) == 0) {
        data_comando = info_arquivo.st_mtime;
        data_comando_ns = info_arquivo.st_mtim.tv_nsec;
    }
    while(1){
    if ((stat("Comando_disjuntor.txt", &info_arquivo) == 0) &&
        ((info_arquivo.st_mtime != data_comando) || (info_arquivo.st_mtim.tv_nsec != data_comando_ns)))
    {
        data_comando = info_arquivo.st_mtime;
        data_comando_ns = info_arquivo.st_mtim.tv_nsec;
        int fechar = -1;
        FILE *arquivo = fopen("Comando_disjuntor.txt", "r");
        if (arquivo != NULL) {
            fscanf(arquivo, "%d", &fechar);
            fclose(arquivo);
        }
        if ((fechar == 1) && (iniciar_espera_25() == false) && (fechamento_bloqueado() == false))
        {
            pedido_fechar_25 = false;
            fechar_disjuntor();
        }
        if (fechar == 0)
        {
            if (pedido_fechar_25 == true)
            {
                pedido_fechar_25 = false;
                aviso("FUNÇÃO 25: ", "ESPERA DO SINCRONISMO CANCELADA");
            }
            aviso("", "COMANDO DE ABRIR O DISJUNTOR");
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_stVal, false);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_stVal, true);
        }
    }
    if (pedido_fechar_25 == true)
        esperar_sincronismo_25();
    if ((stat("Reset_trip.txt", &info_arquivo) == 0) &&
        ((info_arquivo.st_mtime != data_reset) || (info_arquivo.st_mtim.tv_nsec != data_reset_ns)))
    {
        data_reset = info_arquivo.st_mtime;
        data_reset_ns = info_arquivo.st_mtim.tv_nsec;
        falha_sincronismo_25 = false;
        motivo_recusa = "";
        indicacao_81U = false; trip_81U = false;
        indicacao_81O = false; trip_81O = false;
        indicacao_27 = false; trip_27 = false;
        indicacao_59 = false; trip_59 = false;
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind15_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind16_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind17_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind18_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind01_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind02_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind03_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind04_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind05_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind06_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind07_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind08_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind09_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind12_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind13_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind14_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind20_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind21_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind22_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind23_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind24_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind25_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind26_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind27_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind28_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_BFR1RBRF1_OpEx_general, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, false);
        aviso("", "RESET DO TRIP");
    }
    Thread_sleep(100);
    }
}


//Função 86
void funcao_86()
{
    bool disjuntor_aberto_no_trip = false;
    while(1){
    if (IedServer_getBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general) == true)
    {
        if (disjuntor_aberto_no_trip == false)
        {
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_stVal, false);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_stVal, true);
            disjuntor_aberto_no_trip = true;
        }
        if ((bloqueio_86() == false) && (disjuntor_aberto() == true))
        {
            trip_81U = false; enable_81U = true;
            trip_81O = false; enable_81O = true;
            trip_27 = false; enable_27 = true;
            trip_59 = false; enable_59 = true;
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_TRIPPTRC1_Tr_general, false);
        }
    }
    else
        disjuntor_aberto_no_trip = false;
    Thread_sleep(17);
    }
}


//Função 25
static void liberar_25(bool liberar, const char *texto)
{
    liberado_25 = liberar;
    aviso("FUNÇÃO 25: ", texto);
    IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_SYN1RSYN1_Rel_stVal, liberar);
    IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind19_stVal, liberar);
}

void funcao_25()
{
    while(1){
    if (falha_sincronismo_25 == true)
    {
        enable_25 = true;
        if (liberado_25 == true)
            liberar_25(false, "FALHA DE SINCRONISMO - FECHAMENTO BLOQUEADO");
        Thread_sleep(17);
        continue;
    }
    bool sincronismo = false, medicao = false;
    bool linha_morta = (linha_morta_25 > 0) && (tensao_medida == true) && (tensao_primarioA <= linha_morta_25) &&
                       (frequencia_valida_barra == true) && (tensao_barra_25 >= tensao_min_25);
    if ((tensao_medida == true) && (frequencia_valida_linha == true) && (frequencia_valida_barra == true))
    {
        medicao = true;
        dif_tensao_25 = fabs(tensao_primarioA - tensao_barra_25);
        dif_freq_25 = fabs(frequencia_linha - frequencia_barra);
        // diferenca entre os cruzamentos em amostras, levada para -2400 a 2400 (meio segundo)
        double dif_posicao = posicao_cruzamento_barra - posicao_cruzamento_linha;
        if (dif_posicao > 2400) dif_posicao = dif_posicao - 4800;
        if (dif_posicao < -2400) dif_posicao = dif_posicao + 4800;
        dif_ang_25 = fmod(dif_posicao * frequencia_linha * 360.0 / 4800.0, 360.0);
        if (dif_ang_25 > 180) dif_ang_25 = dif_ang_25 - 360;
        if (dif_ang_25 < -180) dif_ang_25 = dif_ang_25 + 360;
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_PRO_SYN1RSYN1_HzInd_stVal, (dif_freq_25 > dif_freq_max_25));

        sincronismo = (tensao_primarioA >= tensao_min_25) && (tensao_barra_25 >= tensao_min_25) &&
                      (dif_tensao_25 <= dif_tensao_max_25) && (dif_freq_25 <= dif_freq_max_25) &&
                      (fabs(dif_ang_25) <= dif_ang_max_25);
    }
    if (sincronismo || linha_morta)
    {
        if ((enable_25 == true) || (liberado_linha_morta_25 != linha_morta))
        {
            gettimeofday(&start_25, NULL);
            enable_25 = false;
            liberado_linha_morta_25 = linha_morta;
            if (liberado_25 == true)
                liberar_25(false, "MUDOU A CONDICAO DE LIBERACAO - FECHAMENTO BLOQUEADO");
        }
        gettimeofday(&stop_25, NULL);
        tempo_decorrido_25 = (float)(stop_25.tv_sec - start_25.tv_sec);
        tempo_decorrido_25 += (stop_25.tv_usec - start_25.tv_usec) / (float)MICRO_PER_SECOND;
        if ((tempo_decorrido_25 >= tempo_25) && (liberado_25 == false))
        {
            if (linha_morta == true)
                liberar_25(true, "LINHA MORTA E BARRA VIVA - FECHAMENTO LIBERADO");
            else
                liberar_25(true, "SINCRONISMO VERIFICADO - FECHAMENTO LIBERADO");
        }
    }
    else
    {
        enable_25 = true;
        if ((liberado_25 == true) && (medicao == true))
            liberar_25(false, "SEM SINCRONISMO - FECHAMENTO BLOQUEADO");
        if ((liberado_25 == true) && (medicao == false))
            liberar_25(false, "SEM MEDIÇÃO DOS DOIS LADOS - FECHAMENTO BLOQUEADO");
    }
    Thread_sleep(17);
    }
}


static int linha_sv = 1, barra_sv = 2;
static char nome_linha[6], nome_barra[8];
extern GSEControlBlock iedModel_CFG_LLN0_gse2;

/* Callback handler for received SV messages */
static void
svUpdateListener (SVSubscriber subscriber, void* parameter, SVSubscriber_ASDU asdu)
{   
    int i;
    const char* svID = SVSubscriber_ASDU_getSvId(asdu);
    if(resposta == true){
        resposta = false;
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind10_stVal, false);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_SVGGIO3_Ind11_stVal, false);
    }

    if ((strcmp(svID,nome_linha))== 0){      
        
        //Cálculo da frequência
        double amostra_tensao_linha = SVSubscriber_ASDU_getINT32(asdu, 32) * 0.01;
        medir_frequencia_linha(amostra_tensao_linha, SVSubscriber_ASDU_getSmpCnt(asdu));
        amostras_sem_barra_25++;
        if (amostras_sem_barra_25 > 480)
            frequencia_valida_barra = false;
        
        SVrms_deltaA = (SVrms_deltaA + pow((SVSubscriber_ASDU_getINT32 (asdu, 0)*0.001),2));
        SVrms_deltaA1 = (SVrms_deltaA1 + pow((SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01),2));
        SVrms_deltaB = (SVrms_deltaB + pow((SVSubscriber_ASDU_getINT32 (asdu, 8)*0.001),2));
        SVrms_deltaB1 = (SVrms_deltaB1 + pow((SVSubscriber_ASDU_getINT32 (asdu, 40)*0.01),2));
        SVrms_deltaC = (SVrms_deltaC + pow((SVSubscriber_ASDU_getINT32 (asdu, 16)*0.001),2));
        SVrms_deltaC1 = (SVrms_deltaC1 + pow((SVSubscriber_ASDU_getINT32 (asdu, 48)*0.01),2));
        SVrms_deltaN = (SVrms_deltaN + pow((SVSubscriber_ASDU_getINT32 (asdu, 24)*0.001),2));
        SVrms_deltaN1 = (SVrms_deltaN1 + pow((SVSubscriber_ASDU_getINT32 (asdu, 56)*0.01),2));

        
        if((SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01)>=0){
            teste[contadorSV1] = (SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01);
        }

        if ((contador1 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01)>=0)){
            max_tensao_a = (SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01);
            contador1 = false;
        }
        if((contador2 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 40)*0.01)>=0)){
            max_tensao_b = (SVSubscriber_ASDU_getINT32 (asdu, 40)*0.01);
            contador2 = false;
        }

        if((contador3 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 48)*0.01)>=0)){
            max_tensao_c = (SVSubscriber_ASDU_getINT32 (asdu, 48)*0.01);
            contador3 = false;
        }
        if ((contador4 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 0)*0.01)>=0)){
            max_corrente_a = (SVSubscriber_ASDU_getINT32 (asdu, 0)*0.01);
            contador4 = false;
        }
        if((contador5 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 8)*0.01)>=0)){
            max_corrente_b = (SVSubscriber_ASDU_getINT32 (asdu, 8)*0.01);
            contador5 = false;
        }

        if((contador6 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 16)*0.01)>=0)){
            max_corrente_c = (SVSubscriber_ASDU_getINT32 (asdu, 16)*0.01);
            contador6 = false;
        }

        if((contador12 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 56)*0.01)>=0)){
            max_tensao_n = (SVSubscriber_ASDU_getINT32 (asdu, 56)*0.01);
            contador12 = false;
        }

        if((contador13 == true)&&((SVSubscriber_ASDU_getINT32 (asdu, 24)*0.001)>=0)){
            max_corrente_n = (SVSubscriber_ASDU_getINT32 (asdu, 24)*0.001);
            contador13 = false;
        }

        if(((SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01)>=0)){
            if(teste[contadorSV1]>teste[contadorSV1-1]){
                if((SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01)>max_tensao_a){
                    max_tensao_a = (SVSubscriber_ASDU_getINT32 (asdu, 32)*0.01);
                    ang1 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }
            }   
        }

        if(((SVSubscriber_ASDU_getINT32 (asdu, 40)*0.01)>=0)){
                if((SVSubscriber_ASDU_getINT32 (asdu, 40)*0.01)>max_tensao_b){
                    max_tensao_b = (SVSubscriber_ASDU_getINT32 (asdu, 40)*0.01);
                    ang2 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }
        }

        if(((SVSubscriber_ASDU_getINT32 (asdu, 48)*0.01)>=0)){
                if((SVSubscriber_ASDU_getINT32 (asdu, 48)*0.01)>max_tensao_c){
                    max_tensao_c = (SVSubscriber_ASDU_getINT32 (asdu, 48)*0.01);
                    ang3 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }   
        }
        if(((SVSubscriber_ASDU_getINT32 (asdu, 0)*0.01)>=0)){
                if((SVSubscriber_ASDU_getINT32 (asdu, 0)*0.01)>max_corrente_a){
                    max_corrente_a = (SVSubscriber_ASDU_getINT32 (asdu, 0)*0.01);
                    ang4 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }  
        }

        if(((SVSubscriber_ASDU_getINT32 (asdu, 8)*0.01)>=0)){
                if((SVSubscriber_ASDU_getINT32 (asdu, 8)*0.01)>max_corrente_b){
                    max_corrente_b = (SVSubscriber_ASDU_getINT32 (asdu, 8)*0.01);
                    ang5 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }
        }

        if(((SVSubscriber_ASDU_getINT32 (asdu, 16)*0.01)>=0)){
                if((SVSubscriber_ASDU_getINT32 (asdu, 16)*0.01)>max_corrente_c){
                    max_corrente_c = (SVSubscriber_ASDU_getINT32 (asdu, 16)*0.01);
                    ang6 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }   
        }

        if(((SVSubscriber_ASDU_getINT32 (asdu, 56)*0.01)>=0)){
                if((SVSubscriber_ASDU_getINT32 (asdu, 56)*0.01)>max_tensao_n){
                    max_tensao_n = (SVSubscriber_ASDU_getINT32 (asdu, 56)*0.01);
                    ang8 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }   
        }

        if(((SVSubscriber_ASDU_getINT32 (asdu, 24)*0.001)>=0)){
                if((SVSubscriber_ASDU_getINT32 (asdu, 24)*0.001)>max_corrente_n){
                    max_corrente_n = (SVSubscriber_ASDU_getINT32 (asdu, 24)*0.001);
                    ang7 = SVSubscriber_ASDU_getSmpCnt(asdu);
                }   
        }
        contadorSV1 += 1;
    }    

    if ((strcmp(svID,nome_barra))== 0){
        double amostra_tensao_barra = SVSubscriber_ASDU_getINT32(asdu, 32) * 0.01;
        amostras_sem_barra_25 = 0;
        soma_quadrados_barra_25 = soma_quadrados_barra_25 + pow(amostra_tensao_barra, 2);
        contador_rms_barra_25++;
        if (contador_rms_barra_25 == 80) {
            tensao_barra_25 = sqrt(soma_quadrados_barra_25 / 80);
            soma_quadrados_barra_25 = 0;
            contador_rms_barra_25 = 0;
        }
        medir_frequencia_barra(amostra_tensao_barra, SVSubscriber_ASDU_getSmpCnt(asdu));
    }

    if (contadorSV1==80)
    {   
        corrente_primarioA = sqrt(SVrms_deltaA / 80);
        corrente_primarioB = sqrt(SVrms_deltaB / 80);
        corrente_primarioC = sqrt(SVrms_deltaC / 80);
        tensao_primarioA = sqrt(SVrms_deltaA1 / 80);
        tensao_primarioB = sqrt(SVrms_deltaB1 / 80);
        tensao_primarioC = sqrt(SVrms_deltaC1 / 80);
        corrente_primarioN = sqrt(SVrms_deltaN / 80);
        tensao_primarioN = sqrt(SVrms_deltaN1 / 80);
        tensao_medida = true;
        
        
        an[1] = (ang1 - ang2)*4.5;
        an[2] = (ang1 - ang3)*4.5;
        an[3] = (ang1 - ang4)*4.5;
        an[4] = (ang1 - ang5)*4.5;
        an[5] = (ang1 - ang6)*4.5;
        an[6] = (ang1 - ang7)*4.5;
        an[7] = (ang1 - ang8)*4.5;

        if(an[1]<0){
            an[1] = 360 + an[1];
        }if(an[2]<0){
            an[2] = 360 + an[2];
        }if(an[3]<0){
            an[3] = 360 + an[3];
        }if(an[4]<0){
            an[4] = 360 + an[4];
        }if(an[5]<0){
            an[5] = 360 + an[5];
        }if(an[6]<0){
            an[6] = 360 + an[6];
        }if(an[7]<0){
            an[7] = 360 + an[7];
        }
        double modulos[6] = {tensao_primarioA, tensao_primarioB, tensao_primarioC,
                             corrente_primarioA, corrente_primarioB, corrente_primarioC};
        for (int k = 1; k < 6; k++)
            if (modulos[k] < 1.0) an[k] = 0;

        /*funcao_50();
        funcao_50N();
        funcao_51();
        funcao_51V();
        funcao_51N();
        funcao_67();
        funcao_67N();*/

        contadorSV3 ++;

        if(contadorSV3 == 30){
            system ("clear");
            printf("  svID=(%s)\n", svID);
            printf("  smpCnt: %i\n", SVSubscriber_ASDU_getSmpCnt(asdu));
            printf("-----------------------------------------------------\n");  
            printf("   A tensão RMS da fase A no primário é: %.2f [V] %.1f°\n", tensao_primarioA, an[0] );
            printf("   A tensão RMS da fase B no primário é: %.2f [V] %.2f°\n", tensao_primarioB, an[1] );
            printf("   A tensão RMS da fase C no primário é: %.2f [V] %.1f°\n", tensao_primarioC, an[2] );
            printf("-----------------------------------------------------\n");
            printf("   A corrente RMS da fase A no primário é: %.2f [A] %.1f°\n", corrente_primarioA, an[3] );
            printf("   A corrente RMS da fase B no primário é: %.2f [A] %.1f°\n", corrente_primarioB, an[4] );
            printf("   A corrente RMS da fase C no primário é: %.2f [A] %.1f°\n", corrente_primarioC, an[5] );
            printf("-----------------------------------------------------\n");
            if (frequencia_valida_linha == true) {
                printf("   Frequencia medida: %.3f Hz\n", frequencia_linha);
                IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_Hz_mag_f, frequencia_linha);
            }
            else {
                printf("   Frequencia medida: --- (sem tensao na fase A)\n");
            }
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind04_stVal)) printf("   FUNCAO 50 (SOBRECORRENTE INSTANTANEA FASE A) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind05_stVal)) printf("   FUNCAO 50 (SOBRECORRENTE INSTANTANEA FASE B) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind06_stVal)) printf("   FUNCAO 50 (SOBRECORRENTE INSTANTANEA FASE C) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind14_stVal)) printf("   FUNCAO 50N (SOBRECORRENTE INSTANTANEA DE NEUTRO) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind20_stVal)) printf("   FUNCAO 51 (SOBRECORRENTE TEMPORIZADA FASE A) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind21_stVal)) printf("   FUNCAO 51 (SOBRECORRENTE TEMPORIZADA FASE B) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind22_stVal)) printf("   FUNCAO 51 (SOBRECORRENTE TEMPORIZADA FASE C) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind01_stVal)) printf("   FUNCAO 51V (SOBRECORRENTE COM RESTRICAO DE TENSAO FASE A) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind02_stVal)) printf("   FUNCAO 51V (SOBRECORRENTE COM RESTRICAO DE TENSAO FASE B) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind03_stVal)) printf("   FUNCAO 51V (SOBRECORRENTE COM RESTRICAO DE TENSAO FASE C) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind13_stVal)) printf("   FUNCAO 51N (SOBRECORRENTE TEMPORIZADA DE NEUTRO) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind07_stVal)) printf("   FUNCAO 67 (DIRECIONAL DE SOBRECORRENTE FASE A) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind08_stVal)) printf("   FUNCAO 67 (DIRECIONAL DE SOBRECORRENTE FASE B) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind09_stVal)) printf("   FUNCAO 67 (DIRECIONAL DE SOBRECORRENTE FASE C) ATUOU\n");
            if (atuou(IEDMODEL_ANN_SVGGIO3_Ind12_stVal)) printf("   FUNCAO 67N (DIRECIONAL DE SOBRECORRENTE DE NEUTRO) ATUOU\n");
            if (indicacao_81U == true) printf("   FUNCAO 81U (SUBFREQUENCIA) ATUOU\n");
            if (indicacao_81O == true) printf("   FUNCAO 81O (SOBREFREQUENCIA) ATUOU\n");
            if ((indicacao_27 == true) && (fase_27A == true)) printf("   FUNCAO 27 (SUBTENSAO FASE A) ATUOU\n");
            if ((indicacao_27 == true) && (fase_27B == true)) printf("   FUNCAO 27 (SUBTENSAO FASE B) ATUOU\n");
            if ((indicacao_27 == true) && (fase_27C == true)) printf("   FUNCAO 27 (SUBTENSAO FASE C) ATUOU\n");
            if ((indicacao_59 == true) && (fase_59A == true)) printf("   FUNCAO 59 (SOBRETENSAO FASE A) ATUOU\n");
            if ((indicacao_59 == true) && (fase_59B == true)) printf("   FUNCAO 59 (SOBRETENSAO FASE B) ATUOU\n");
            if ((indicacao_59 == true) && (fase_59C == true)) printf("   FUNCAO 59 (SOBRETENSAO FASE C) ATUOU\n");
            if (dif_tensao_max_25 > 0) {
                if (frequencia_valida_barra == true) {
                    printf("   Barra (%s): %.2f [V] | %.3f Hz\n", nome_barra, tensao_barra_25, frequencia_barra);
                    if (frequencia_valida_linha == true)
                        printf("   Diferencas linha-barra: %.2f [V] | %.3f Hz | %.1f graus\n", dif_tensao_25, dif_freq_25, dif_ang_25);
                    else
                        printf("   Diferencas linha-barra: %.2f [V] | --- (sem tensao na linha)\n", dif_tensao_25);
                }
                else {
                    printf("   Barra (%s): --- (sem amostras ou sem tensao)\n", nome_barra);
                }
                if (falha_sincronismo_25 == true)
                    printf("   FUNCAO 25: FALHA DE SINCRONISMO (fechamento travado ate o reset)\n");
                else if (pedido_fechar_25 == true)
                    printf("   FUNCAO 25: AGUARDANDO SINCRONISMO PARA FECHAR (%.1f de %.1f s)\n", tempo_pedido_25, tempo_max_25);
                else if (liberado_25 == false)
                    printf("   FUNCAO 25: SEM SINCRONISMO (fechamento bloqueado)\n");
                else if (liberado_linha_morta_25 == true)
                    printf("   FUNCAO 25: LINHA MORTA E BARRA VIVA (fechamento liberado)\n");
                else
                    printf("   FUNCAO 25: SINCRONISMO OK (fechamento liberado)\n");
            }
            if (disjuntor_aberto() == true)
                printf("   DISJUNTOR: ABERTO\n");
            else
                printf("   DISJUNTOR: FECHADO\n");
            if (bloqueio_86() == true)
                printf("   TRIP ATIVO - BLOQUEIO 86 (aguardando reset do trip)\n");
            if (motivo_recusa[0] != '\0')
                printf("   COMANDO DE FECHAR RECUSADO: %s\n", motivo_recusa);
            printf("-----------------------------------------------------\n");
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_A_phsA_cVal_mag_f, corrente_primarioA);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_A_phsB_cVal_mag_f, corrente_primarioB);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_A_phsC_cVal_mag_f, corrente_primarioC);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_PPV_phsAB_cVal_mag_f, tensao_primarioA);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_PPV_phsBC_cVal_mag_f, tensao_primarioB);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_PPV_phsCA_cVal_mag_f, tensao_primarioC);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_A_phsA_cVal_ang_f, an[3]);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_A_phsB_cVal_ang_f, an[4]);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_A_phsC_cVal_ang_f, an[5]);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_PPV_phsAB_cVal_ang_f, an[0]);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_PPV_phsBC_cVal_ang_f, an[1]);
            IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_MET_METMMXU1_PPV_phsCA_cVal_ang_f, an[2]);
            contadorSV3 = 0;
        }

        contadorSV1=0;
        SVrms_deltaA=0;
        SVrms_deltaB=0;
        SVrms_deltaC=0;
        SVrms_deltaA1=0;
        SVrms_deltaB1=0;
        SVrms_deltaC1=0;
        SVrms_deltaN=0;
        SVrms_deltaN1=0;
        contador1 = true;
        contador2 = true;
        contador3 = true;
        contador4 = true;
        contador5 = true;
        contador6 = true;
        contador12 = true;
        contador13 = true;
    }
}


ControlHandlerResult
controlHandlerForBinaryOutput(ControlAction action, void* parameter, MmsValue* value, bool test)
{
    if ((MmsValue_getType(value) == MMS_BOOLEAN) && (MmsValue_getBoolean(value) == true) &&
        (iniciar_espera_25() == true))
        return CONTROL_RESULT_OK;
    if ((MmsValue_getType(value) == MMS_BOOLEAN) && (MmsValue_getBoolean(value) == true) &&
        (fechamento_bloqueado() == true))
        return CONTROL_RESULT_FAILED;

    if (MmsValue_getType(value) == MMS_BOOLEAN) {
        printf("received binary control command: ");

        if (MmsValue_getBoolean(value)){
            printf("on\n");

            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_stVal, true);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_stVal, false);
        }
        else{
            printf("off\n");

            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_stVal, false);
            IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_stVal, true);
        }
            
    }
    uint64_t timestamp = Hal_getTimeInMs();

    if (parameter == IEDMODEL_CON_RBGGIO1_SPCSO01) {
        IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_t, timestamp);
        IedServer_updateAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_stVal, value);
    }

    if (parameter == IEDMODEL_CON_RBGGIO1_SPCSO02) {
        IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_t, timestamp);
        IedServer_updateAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_stVal, value);
    }

    if (parameter == IEDMODEL_CON_RBGGIO1_SPCSO03) {
        IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO03_t, timestamp);
        IedServer_updateAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO03_stVal, value);
    }

    if (parameter == IEDMODEL_CON_RBGGIO1_SPCSO04) {
        IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO04_t, timestamp);
        IedServer_updateAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO04_stVal, value);
    }

    if (parameter == IEDMODEL_CON_RBGGIO1_SPCSO05) {
        IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO05_t, timestamp);
        IedServer_updateAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO05_stVal, value);
    }

    if (parameter == IEDMODEL_CON_RBGGIO1_SPCSO06) {
        IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO06_t, timestamp);
        IedServer_updateAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO06_stVal, value);
    }

    if (parameter == IEDMODEL_CON_RBGGIO1_SPCSO07) {
        IedServer_updateUTCTimeAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO07_t, timestamp);
        IedServer_updateAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO07_stVal, value);
    }

    if (parameter == IEDMODEL_PRO_BKR1CSWI1_Pos) {
        //IedServer_getAttributeValue(iedServer, IEDMODEL_PRO_BKR1CSWI1_Pos_Oper_ctlVal);
        
    }

    return CONTROL_RESULT_OK;
}

static void
goCbEventHandler(MmsGooseControlBlock goCb, int event, void* parameter)
{
    printf("Access to GoCB: %s\n", MmsGooseControlBlock_getName(goCb));
    printf("         GoEna: %i\n", MmsGooseControlBlock_getGoEna(goCb));
}

//Função Listener

static void
gooseListener(GooseSubscriber subscriber, void* parameter)
{
    MmsValue* values = GooseSubscriber_getDataSetValues(subscriber);

    char buffer[50];

    MmsValue_printToBuffer(values, buffer, 50);


    char b; char c; char d;

    b = buffer[1];
    c = buffer[6];
    d = buffer[11];
    uint64_t y = Hal_getTimeInMs();

    printf("-------------------------------------------------------------------------------------------------------------\n");            
    printf("                               PRIMEIRA MENSAGEM GOOSE ASSINADA VIED 1                                       \n");
    printf("-------------------------------------------------------------------------------------------------------------\n");

}

static void
gooseListener1(GooseSubscriber subscriber, void* parameter)
{
    MmsValue* values = GooseSubscriber_getDataSetValues(subscriber);

    char buffer[50];

    MmsValue_printToBuffer(values, buffer, 50);


    char b; char c; char d;

    b = buffer[1];
    c = buffer[6];
    d = buffer[11];
    uint64_t y = Hal_getTimeInMs();

    printf("-------------------------------------------------------------------------------------------------------------\n");            
    printf("                               PRIMEIRA MENSAGEM GOOSE ASSINADA VIED 2                                       \n");
    printf("-------------------------------------------------------------------------------------------------------------\n");

}

static void
gooseListener2(GooseSubscriber subscriber, void* parameter)
{
    MmsValue* values = GooseSubscriber_getDataSetValues(subscriber);

    char buffer[50];

    MmsValue_printToBuffer(values, buffer, 50);


    char b; char c; char d;

    b = buffer[1];
    c = buffer[6];
    d = buffer[11];
    uint64_t y = Hal_getTimeInMs();

    if(b == 116){
        IedServer_updateDbposValue(iedServer, IEDMODEL_PRO_BK1XCBR1_Pos_stVal, DBPOS_ON);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01_stVal, false);
    }else{
        IedServer_updateDbposValue(iedServer, IEDMODEL_PRO_BK1XCBR1_Pos_stVal, DBPOS_OFF);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02_stVal, false);
    }

    /*printf("-------------------------------------------------------------------------------------------------------------\n");            
    printf("                               PRIMEIRA MENSAGEM GOOSE ASSINADA VIED 3                                       \n");
    printf("-------------------------------------------------------------------------------------------------------------\n");*/

}

int
main(int argc, char** argv)
{
    FILE *origem = fopen("Origem_SV.txt", "r");
    if (origem != NULL) {
        fscanf(origem, "%d", &linha_sv);
        fscanf(origem, "%d", &barra_sv);
        fclose(origem);
    }
    if ((linha_sv < 1) || (linha_sv > 16))
        linha_sv = 1;
    if ((barra_sv < 0) || (barra_sv > 16))
        barra_sv = 0;
    sprintf(nome_linha, "VMU%02d", linha_sv);
    if (barra_sv == 0)
        strcpy(nome_barra, "nenhuma");
    else
        sprintf(nome_barra, "VMU%02d", barra_sv);
    iedModel_CFG_LLN0_gse2.address->appId = 0x10 * (linha_sv - 1) + 0x0A;
    iedModel_CFG_LLN0_gse2.address->dstAddress[5] = 0x10 * (linha_sv - 1) + 0x0A;
    printf("vIED: linha = %s | barra = %s\n", nome_linha, nome_barra);

    IedServerConfig config = IedServerConfig_create();

    iedServer = IedServer_createWithConfig(&iedModel, NULL, config);

    IedServerConfig_destroy(config);

    SVReceiver receiverSV = SVReceiver_create();
    

    if (argc > 1) {
        char* ethernetIfcID = argv[1];

        printf("Using GOOSE interface: %s\n", ethernetIfcID);

        /* set GOOSE interface for all GOOSE publishers (GCBs) */
        IedServer_setGooseInterfaceId(iedServer, ethernetIfcID);
        SVReceiver_setInterfaceId(receiverSV, ethernetIfcID);
    }

    if (argc > 2) {
        char* ethernetIfcID = argv[2];

        printf("Using GOOSE interface for GenericIO/LLN0.gcbAnalogValues: %s\n", ethernetIfcID);

        /* set GOOSE interface for a particular GOOSE publisher (GCB) */
        IedServer_setGooseInterfaceIdEx(iedServer, IEDMODEL_CFG_LLN0, "BRep0201", ethernetIfcID);
    }

    FILE *file;
    file = fopen("Ajustes_50.txt", "r");
    fscanf(file, "%f\n", &pick_up_50);
    fclose(file);

    FILE *file1;
    file1 = fopen("Ajustes_50N.txt", "r");
    fscanf(file1, "%f\n", &pick_up_50N);
    fclose(file1);

    FILE *file2;
    file2 = fopen("Ajustes_51.txt", "r");
    fscanf(file2, "%f\n", &pick_up_51);
    fscanf(file2, "%f\n", &K_51);
    fscanf(file2, "%f\n", &alfa_51);
    fscanf(file2, "%f\n", &dial_51);
    fclose(file2);

    FILE *file3;
    file3 = fopen("Ajustes_51V.txt", "r");
    fscanf(file3, "%f\n", &pick_up_51V);
    fscanf(file3,"%f\n", &tensao_51V);
    fscanf(file3, "%f\n", &K_51V);
    fscanf(file3, "%f\n", &alfa_51V);
    fscanf(file3, "%f\n", &dial_51V);
    fclose(file3);

    FILE *file4;
    file4 = fopen("Ajustes_51N.txt", "r");
    fscanf(file4, "%f\n", &pick_up_51N);
    fscanf(file4, "%f\n", &K_51N);
    fscanf(file4, "%f\n", &alfa_51N);
    fscanf(file4, "%f\n", &dial_51N);
    fclose(file4);

    FILE *file5;
    file5 = fopen("Ajustes_67.txt", "r");
    fscanf(file5, "%f\n", &pick_up_67);
    fscanf(file5, "%f\n", &K_67);
    fscanf(file5, "%f\n", &alfa_67);
    fscanf(file5, "%f\n", &dial_67);
    fscanf(file5, "%f\n", &atm_67);
    fclose(file5);

    FILE *file6;
    file6 = fopen("Ajustes_67N.txt", "r");
    fscanf(file6, "%f\n", &pick_up_67N);
    fscanf(file6, "%f\n", &K_67N);
    fscanf(file6, "%f\n", &alfa_67N);
    fscanf(file6, "%f\n", &dial_67N);
    fscanf(file6, "%f\n", &atm_67N);
    fclose(file6);

    FILE *file7;
    file7 = fopen("Ajustes_81.txt", "r");
    if (file7 != NULL) {
        fscanf(file7, "%f\n", &pick_up_81U);
        fscanf(file7, "%f\n", &tempo_81U);
        fscanf(file7, "%f\n", &pick_up_81O);
        fscanf(file7, "%f\n", &tempo_81O);
        fclose(file7);
    }

    FILE *file8;
    file8 = fopen("Ajustes_27.txt", "r");
    if (file8 != NULL) {
        fscanf(file8, "%f\n", &pick_up_27);
        fscanf(file8, "%f\n", &tempo_27);
        fclose(file8);
    }

    FILE *file9;
    file9 = fopen("Ajustes_59.txt", "r");
    if (file9 != NULL) {
        fscanf(file9, "%f\n", &pick_up_59);
        fscanf(file9, "%f\n", &tempo_59);
        fclose(file9);
    }

    FILE *file10;
    file10 = fopen("Ajustes_25.txt", "r");
    if (file10 != NULL) {
        fscanf(file10, "%f\n", &dif_tensao_max_25);
        fscanf(file10, "%f\n", &dif_freq_max_25);
        fscanf(file10, "%f\n", &dif_ang_max_25);
        fscanf(file10, "%f\n", &tensao_min_25);
        fscanf(file10, "%f\n", &tempo_25);
        fscanf(file10, "%f\n", &linha_morta_25);
        fscanf(file10, "%f\n", &tempo_max_25);
        fclose(file10);
    }

    FILE *arquivo_86 = fopen("Ajustes_86.txt", "r");
    if (arquivo_86 != NULL) {
        char codigo[12];
        strcpy(funcoes_86, " ");
        while ((strlen(funcoes_86) < 85) && (fscanf(arquivo_86, "%10s", codigo) == 1)) {
            strcat(funcoes_86, codigo);
            strcat(funcoes_86, " ");
        }
        fclose(arquivo_86);
    }
    printf("vIED: funcoes com bloqueio 86:%s\n", funcoes_86);

    /*Preparando o código para receber mensagens SV*/

    SVSubscriber subscriberSV = SVSubscriber_create(NULL, 0x4000);
    SVSubscriber_setListener(subscriberSV, svUpdateListener, NULL);
    SVReceiver_addSubscriber(receiverSV, subscriberSV);


    //Habilitando a publicação de mensagens GOOSE
    IedServer_enableGoosePublishing(iedServer);

    //Recepção e Assinatura de mensagens GOOSE
    char *interface_rede = "lo";
    if (argc > 1)
        interface_rede = argv[1];
    GooseReceiver receiver = GooseReceiver_create();
    GooseReceiver_setInterfaceId(receiver, interface_rede);
    GooseReceiver receiver_mu = GooseReceiver_create();
    GooseReceiver_setInterfaceId(receiver_mu, interface_rede);
    GooseSubscriber subscriber = GooseSubscriber_create("SEL_751_1CFG/LLN0$GO$GOOSE_SL_1", NULL); //Especificação de quem o ied irá receber as mensagens goose
    GooseSubscriber subscriber1 = GooseSubscriber_create("VIED_50_2CFG/LLN0$GO$GOOSE_VIED_50_2", NULL); //Especificação de quem o ied irá receber as mensagens goose
    GooseSubscriber subscriber2 = GooseSubscriber_create("MUBinIO_BinaryInputs/LLN0$GO$VMU_01_GOOSE", NULL); //Especificação de quem o ied irá receber as mensagens goose
    GooseSubscriber_setListener(subscriber, gooseListener, iedServer);
    GooseSubscriber_setListener(subscriber1, gooseListener1, iedServer);
    GooseSubscriber_setAppId(subscriber2, 0x10 * (linha_sv - 1) + 0x01);
    GooseSubscriber_setListener(subscriber2, gooseListener2, iedServer);
    GooseReceiver_addSubscriber(receiver, subscriber);
    GooseReceiver_addSubscriber(receiver, subscriber1);
    GooseReceiver_addSubscriber(receiver_mu, subscriber2);

    //Ligação dos Servidores
    GooseReceiver_start(receiver);
    GooseReceiver_start(receiver_mu);
    SVReceiver_start(receiverSV);

    //Ligação dos Servidores para cada função de proteção
    if (pick_up_50 > 0)
    {
        thread_50 = Thread_create((ThreadExecutionFunction)funcao_50, (void *) thread_50, false);
        Thread_start(thread_50);
    }
    if (pick_up_50N > 0)
    {
        thread_50N = Thread_create((ThreadExecutionFunction)funcao_50N, (void *) thread_50N, false);
        Thread_start(thread_50N);
    }
    if (pick_up_51 > 0)
    {
        thread_51 = Thread_create((ThreadExecutionFunction)funcao_51, (void *) thread_51, false);
        Thread_start(thread_51);
    }
    if (pick_up_51V > 0)
    {
        thread_51V = Thread_create((ThreadExecutionFunction)funcao_51V, (void *) thread_51V, false);
        Thread_start(thread_51V);
    }
    if (pick_up_51N > 0)
    {
        thread_51N = Thread_create((ThreadExecutionFunction)funcao_51N, (void *) thread_51N, false);
        Thread_start(thread_51N);
    }
    if (pick_up_67 > 0)
    {
        thread_67 = Thread_create((ThreadExecutionFunction)funcao_67, (void *) thread_67, false);
        Thread_start(thread_67);
    }
    if (pick_up_67N > 0)
    {
        thread_67N = Thread_create((ThreadExecutionFunction)funcao_67N, (void *) thread_67N, false);
        Thread_start(thread_67N);
    }
    if ((pick_up_81U > 0) || (pick_up_81O > 0))
    {
        thread_81 = Thread_create((ThreadExecutionFunction)funcao_81, (void *) thread_81, false);
        Thread_start(thread_81);
    }
    if (pick_up_27 > 0)
    {
        thread_27 = Thread_create((ThreadExecutionFunction)funcao_27, (void *) thread_27, false);
        Thread_start(thread_27);
    }
    if (pick_up_59 > 0)
    {
        thread_59 = Thread_create((ThreadExecutionFunction)funcao_59, (void *) thread_59, false);
        Thread_start(thread_59);
    }
    if (dif_tensao_max_25 > 0)
    {
        thread_25 = Thread_create((ThreadExecutionFunction)funcao_25, (void *) thread_25, false);
        Thread_start(thread_25);
    }
    thread_reset = Thread_create((ThreadExecutionFunction)funcao_reset_trip, (void *) thread_reset, false);
    Thread_start(thread_reset);
    thread_86 = Thread_create((ThreadExecutionFunction)funcao_86, (void *) thread_86, false);
    Thread_start(thread_86);

    IedServer_setGoCBHandler(iedServer, goCbEventHandler, NULL);

    /* MMS server will be instructed to start listening to client connections. */
    IedServer_start(iedServer, 102);

    IedServer_setControlHandler(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO01, (ControlHandler) controlHandlerForBinaryOutput,
    IEDMODEL_CON_RBGGIO1_SPCSO01);

    IedServer_setControlHandler(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO02, (ControlHandler) controlHandlerForBinaryOutput,
    IEDMODEL_CON_RBGGIO1_SPCSO02);

    IedServer_setControlHandler(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO03, (ControlHandler) controlHandlerForBinaryOutput,
    IEDMODEL_CON_RBGGIO1_SPCSO03);

    IedServer_setControlHandler(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO04, (ControlHandler) controlHandlerForBinaryOutput,
    IEDMODEL_CON_RBGGIO1_SPCSO04);

    IedServer_setControlHandler(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO05, (ControlHandler) controlHandlerForBinaryOutput,
    IEDMODEL_CON_RBGGIO1_SPCSO05);

    IedServer_setControlHandler(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO06, (ControlHandler) controlHandlerForBinaryOutput,
    IEDMODEL_CON_RBGGIO1_SPCSO06);

    IedServer_setControlHandler(iedServer, IEDMODEL_CON_RBGGIO1_SPCSO07, (ControlHandler) controlHandlerForBinaryOutput,
    IEDMODEL_CON_RBGGIO1_SPCSO07);

    IedServer_setControlHandler(iedServer, IEDMODEL_PRO_BKR1CSWI1_Pos, (ControlHandler) controlHandlerForBinaryOutput, IEDMODEL_PRO_BKR1CSWI1_Pos);

    if (!IedServer_isRunning(iedServer)) {
        printf("Starting server failed! Exit.\n");
        IedServer_destroy(iedServer);
        exit(-1);
    }

    running = 1;

    signal(SIGINT, sigint_handler);

    while (running) {

        IedServer_updateFloatAttributeValue(iedServer, IEDMODEL_ANN_MVGGIO12_AnIn01_mag_f, corrente_primarioA);
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_ANN_INAGGIO1_Ind01_stVal, true);

        Thread_sleep(17);

    }

    /* stop MMS server - close TCP server socket and all client sockets */
        IedServer_stop(iedServer);

        SVReceiver_stop(receiverSV);


    return 0;
} /* main() */