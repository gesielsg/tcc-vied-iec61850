/*
 *  iec61850_9_2_LE_example.c
 *
 *  Copyright 2016 Michael Zillgith
 *
 *  This file is part of libIEC61850.
 *
 *  libIEC61850 is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  libIEC61850 is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with libIEC61850.  If not, see <http://www.gnu.org/licenses/>.
 *
 *  See COPYING file for the complete license text.
 */

#include "goose_receiver.h"
#include "goose_subscriber.h"
#include "iec61850_server.h"
#include "sv_publisher.h"
#include "hal_thread.h"
#include <signal.h>
#include <stdlib.h>
#include <stdio.h>

#include <time.h>
#include <stdint.h>
#include <errno.h>
#include <sys/stat.h>

#define NS_POR_SEGUNDO 1000000000ULL

#define _USE_MATH_DEFINES
#include <math.h>

/* Include the generated header with the model access handles */
#include "static_model.h"

/* import IEC 61850 device model created from SCL-File */
extern IedModel iedModel;
static IedServer iedServer = NULL;

static int running = 0;
static int svcbEnabled = 1;

void sigint_handler(int signalId)
{
    running = 0;
}

static int amp1;
static int amp2;
static int amp3;
static int amp4;

static int amp1q;
static int amp2q;
static int amp3q;
static int amp4q;

static int vol1;
static int vol2;
static int vol3;
static int vol4;

static int vol1q;
static int vol2q;
static int vol3q;
static int vol4q;

static SVPublisher svPublisher;
static SVPublisher_ASDU asdu;

static float vol10, vol20, vol30;
static float amp10, amp20, amp30;
static float an[6], frequencia;

static int id_mu = 1;
static bool disjuntor_aberto = false;
static char nome_mu[6];
extern GSEControlBlock iedModel_BinIO_BinaryInputs_LLN0_gse0;

static void
esperar_amostra(struct timespec inicio_envio, uint64_t numero_amostra)
{
    // instante da amostra n: inicio + n/4800 s (n * 625000/3 ns)
    uint64_t instante_ns = inicio_envio.tv_sec * NS_POR_SEGUNDO + inicio_envio.tv_nsec;
    instante_ns += numero_amostra * 625000ULL / 3;

    struct timespec instante;
    instante.tv_sec = instante_ns / NS_POR_SEGUNDO;
    instante.tv_nsec = instante_ns % NS_POR_SEGUNDO;

    while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &instante, NULL) == EINTR);
}

static void
setupSVPublisher(const char *svInterface)
{
    svPublisher = SVPublisher_create(NULL, svInterface);

    if (svPublisher)
    {

        asdu = SVPublisher_addASDU(svPublisher, nome_mu, NULL, 1);

        amp1 = SVPublisher_ASDU_addINT32(asdu);
        amp1q = SVPublisher_ASDU_addQuality(asdu);
        amp2 = SVPublisher_ASDU_addINT32(asdu);
        amp2q = SVPublisher_ASDU_addQuality(asdu);
        amp3 = SVPublisher_ASDU_addINT32(asdu);
        amp3q = SVPublisher_ASDU_addQuality(asdu);
        amp4 = SVPublisher_ASDU_addINT32(asdu);
        amp4q = SVPublisher_ASDU_addQuality(asdu);

        vol1 = SVPublisher_ASDU_addINT32(asdu);
        vol1q = SVPublisher_ASDU_addQuality(asdu);
        vol2 = SVPublisher_ASDU_addINT32(asdu);
        vol2q = SVPublisher_ASDU_addQuality(asdu);
        vol3 = SVPublisher_ASDU_addINT32(asdu);
        vol3q = SVPublisher_ASDU_addQuality(asdu);
        vol4 = SVPublisher_ASDU_addINT32(asdu);
        vol4q = SVPublisher_ASDU_addQuality(asdu);

        SVPublisher_ASDU_setSmpCntWrap(asdu, 4800);
        SVPublisher_ASDU_setRefrTm(asdu, 0);

        SVPublisher_setupComplete(svPublisher);

        // smpSynch = 1: amostras sincronizadas pelo relogio local do computador
        SVPublisher_ASDU_setSmpSynch(asdu, 1);
    }
}

static void sVCBEventHandler(SVControlBlock *svcb, int event, void *parameter)
{
    if (event == IEC61850_SVCB_EVENT_ENABLE)
        svcbEnabled = 1;
    else if (event == IEC61850_SVCB_EVENT_DISABLE)
        svcbEnabled = 0;
}

static void
goCbEventHandler(MmsGooseControlBlock goCb, int event, void *parameter)
{
    printf("Access to GoCB: %s\n", MmsGooseControlBlock_getName(goCb));
    printf("         GoEna: %i\n", MmsGooseControlBlock_getGoEna(goCb));
}

static void
gooseListener(GooseSubscriber subscriber, void *parameter)
{
    MmsValue *values = GooseSubscriber_getDataSetValues(subscriber);

    char buffer[50];

    MmsValue_printToBuffer(values, buffer, 50);

    char b;
    char c;
    char d;

    b = buffer[1];
    c = buffer[7];
    d = buffer[11];
    uint64_t y = Hal_getTimeInMs();

    // printf("\n%d\n%d\n", b, c);

    if (b == 116)
    {
        disjuntor_aberto = false;
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_BinIO_BinaryInputs_LPDI3_In_stVal, true);
        FILE *file;
        file = fopen("AjustesMU.txt", "r");
        fscanf(file, "%f\n", &amp10);
        fscanf(file, "%f\n", &an[0]);
        fscanf(file, "%f\n", &amp20);
        fscanf(file, "%f\n", &an[1]);
        fscanf(file, "%f\n", &amp30);
        fscanf(file, "%f\n", &an[2]);
        fscanf(file, "%f\n", &vol10);
        fscanf(file, "%f\n", &an[3]);
        fscanf(file, "%f\n", &vol20);
        fscanf(file, "%f\n", &an[4]);
        fscanf(file, "%f\n", &vol30);
        fscanf(file, "%f\n", &an[5]);
        fscanf(file, "%f\n", &frequencia);
        fclose(file);
    }

    if (c == 116)
    {
        disjuntor_aberto = true;
        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_BinIO_BinaryInputs_LPDI3_In_stVal, false);
        amp10 = 0;
        amp20 = 0;
        amp30 = 0;
        vol10 = 0;
        vol20 = 0;
        vol30 = 0;
        an[0] = 0;
        an[1] = 0;
        an[2] = 0;
        an[3] = 0;
        an[4] = 0;
        an[5] = 0;
    }
    /*
    printf("-------------------------------------------------------------------------------------------------------------\n");
    printf("                               PRIMEIRA MENSAGEM GOOSE ASSINADA VIED 1                                       \n");
    printf("-------------------------------------------------------------------------------------------------------------\n");
    */
}

int main(int argc, char **argv)
{
    char *svInterface;

    FILE *arquivo_id = fopen("ID_MU.txt", "r");
    if (arquivo_id != NULL) {
        fscanf(arquivo_id, "%d", &id_mu);
        fclose(arquivo_id);
    }
    if ((id_mu < 1) || (id_mu > 16))
        id_mu = 1;
    sprintf(nome_mu, "VMU%02d", id_mu);
    iedModel_BinIO_BinaryInputs_LLN0_gse0.address->appId = 0x10 * (id_mu - 1) + 0x01;
    iedModel_BinIO_BinaryInputs_LLN0_gse0.address->dstAddress[5] = 0x10 * (id_mu - 1);
    printf("vMU: esta e a %s (porta MMS %d)\n", nome_mu, 119 + id_mu);

    IedServerConfig config = IedServerConfig_create();

    iedServer = IedServer_createWithConfig(&iedModel, NULL, config);

    IedServerConfig_destroy(config);

    // IedServer iedServer = IedServer_create(&iedModel);

    if (argc > 1)
    {
        svInterface = argv[1];
        char *ethernetIfcID = argv[1];
        printf("Using GOOSE interface: %s\n", ethernetIfcID);
        IedServer_setGooseInterfaceId(iedServer, ethernetIfcID);
    }

    if (argc > 2)
    {
        svInterface = "eth0";
        char *ethernetIfcID = argv[2];
        printf("Using GOOSE interface for GenericIO/LLN0.gcbAnalogValues: %s\n", ethernetIfcID);
        // IedServer_setGooseInterfaceIdEx(iedServer, IEDMODEL_CFG_LLN0, "BRep0201", ethernetIfcID);
    }

    IedServer_enableGoosePublishing(iedServer);
    GooseReceiver receiver = GooseReceiver_create();
    char *interface_rede = "lo";
    if (argc > 1)
        interface_rede = argv[1];
    GooseReceiver_setInterfaceId(receiver, interface_rede);
    GooseSubscriber subscriber = GooseSubscriber_create("VIED_21L1CFG/LLN0$GO$CONTROL_BK", NULL); // Especificação de quem o ied irá receber as mensagens goose
    GooseSubscriber_setAppId(subscriber, 0x10 * (id_mu - 1) + 0x0A);
    GooseSubscriber_setListener(subscriber, gooseListener, iedServer);
    GooseReceiver_addSubscriber(receiver, subscriber);
    GooseReceiver_start(receiver);

    IedServer_setGoCBHandler(iedServer, goCbEventHandler, NULL);

    /* MMS server will be instructed to start listening to client connections. */
    IedServer_start(iedServer, 119 + id_mu);

    if (!IedServer_isRunning(iedServer))
    {
        printf("Starting server failed! Exit.\n");
        IedServer_destroy(iedServer);
        exit(-1);
    }

    running = 1;

    signal(SIGINT, sigint_handler);

    setupSVPublisher(svInterface);

    if (svPublisher)
    {

        IedServer_updateBooleanAttributeValue(iedServer, IEDMODEL_BinIO_BinaryInputs_LPDI3_In_stVal, true);
        IedServer_enableGoosePublishing(iedServer);

        SVControlBlock *svcb = IedModel_getSVControlBlock(&iedModel, IEDMODEL_Mod3_MU2_LLN0, "MSVCB01");

        if (svcb == NULL)
        {
            printf("Lookup svcb failed!\n");
            exit(1);
        }

        IedServer_setSVCBHandler(iedServer, svcb, sVCBEventHandler, NULL);

        Quality q = QUALITY_VALIDITY_GOOD;

        // int vol = (int) (6350.f * sqrt(2));
        // int amp = (int) (350.f);
        static float phaseAngle = 0.f;

        FILE *file;
        file = fopen("AjustesMU.txt", "r");
        fscanf(file, "%f\n", &amp10);
        fscanf(file, "%f\n", &an[0]);
        fscanf(file, "%f\n", &amp20);
        fscanf(file, "%f\n", &an[1]);
        fscanf(file, "%f\n", &amp30);
        fscanf(file, "%f\n", &an[2]);
        fscanf(file, "%f\n", &vol10);
        fscanf(file, "%f\n", &an[3]);
        fscanf(file, "%f\n", &vol20);
        fscanf(file, "%f\n", &an[4]);
        fscanf(file, "%f\n", &vol30);
        fscanf(file, "%f\n", &an[5]);
        fscanf(file, "%f\n", &frequencia);
        fclose(file);

        struct stat info_arquivo;
        stat("AjustesMU.txt", &info_arquivo);
        time_t data_ajustes = info_arquivo.st_mtime;
        long data_ajustes_ns = info_arquivo.st_mtim.tv_nsec;
        printf("vMU: f = %.3f Hz | Va = %.1f V | Vb = %.1f V | Vc = %.1f V\n", frequencia, vol10, vol20, vol30);
        fflush(stdout);

        int voltageA;
        int voltageB;
        int voltageC;
        int voltageN;
        int currentA;
        int currentB;
        int currentC;
        int currentN;

        int sampleCount = 0;
        double T = 0;
        double inter, x;
        double fase = 0;

        int print = 0;

        inter = 1.0/4800.0;
        // printf("\n %f \n", inter);

        uint64_t nextCycleStart = Hal_getTimeInMs() + 1000;

        // le a hora do computador e o relogio monotonico no mesmo instante
        struct timespec agora;
        clock_gettime(CLOCK_REALTIME, &agora);
        struct timespec inicio_envio;
        clock_gettime(CLOCK_MONOTONIC, &inicio_envio);

        // primeira amostra no proximo multiplo de 1/4800 s da hora do computador
        // (numero da amostra desde 1970), para o smpCnt voltar a zero na virada do segundo
        uint64_t agora_ns = agora.tv_sec * NS_POR_SEGUNDO + agora.tv_nsec;
        uint64_t amostra_inicial = (agora_ns * 3 + 624999) / 625000;
        uint64_t inicio_ns = amostra_inicial * 625000 / 3;
        inicio_envio.tv_nsec += inicio_ns - agora_ns;
        if (inicio_envio.tv_nsec >= NS_POR_SEGUNDO) {
            inicio_envio.tv_sec++;
            inicio_envio.tv_nsec -= NS_POR_SEGUNDO;
        }
        sampleCount = amostra_inicial % 4800;

        uint64_t numero_amostra = 0;

        // fase inicial pela hora da primeira amostra
        uint64_t inicio_s = inicio_ns / NS_POR_SEGUNDO;
        uint64_t inicio_resto_ns = inicio_ns % NS_POR_SEGUNDO;
        fase = 2 * M_PI * (fmod((double)frequencia * (double)inicio_s, 1.0) + (double)frequencia * inicio_resto_ns * 1e-9);
        fase = fmod(fase, 2 * M_PI);

        esperar_amostra(inicio_envio, 0);

        while (running)
        {

            if (numero_amostra % 48 == 0) {
                if ((stat("AjustesMU.txt", &info_arquivo) == 0) &&
                    ((info_arquivo.st_mtime != data_ajustes) || (info_arquivo.st_mtim.tv_nsec != data_ajustes_ns))) {
                    data_ajustes = info_arquivo.st_mtime;
                    data_ajustes_ns = info_arquivo.st_mtim.tv_nsec;
                    file = NULL;
                    if (disjuntor_aberto == false)
                        file = fopen("AjustesMU.txt", "r");
                    if (file != NULL) {
                        fscanf(file, "%f\n", &amp10);
                        fscanf(file, "%f\n", &an[0]);
                        fscanf(file, "%f\n", &amp20);
                        fscanf(file, "%f\n", &an[1]);
                        fscanf(file, "%f\n", &amp30);
                        fscanf(file, "%f\n", &an[2]);
                        fscanf(file, "%f\n", &vol10);
                        fscanf(file, "%f\n", &an[3]);
                        fscanf(file, "%f\n", &vol20);
                        fscanf(file, "%f\n", &an[4]);
                        fscanf(file, "%f\n", &vol30);
                        fscanf(file, "%f\n", &an[5]);
                        fscanf(file, "%f\n", &frequencia);
                        fclose(file);
                        printf("vMU: AjustesMU.txt relido: f = %.3f Hz | Va = %.1f V | Vb = %.1f V | Vc = %.1f V\n",
                               frequencia, vol10, vol20, vol30);
                        fflush(stdout);
                    }
                }
            }

            x = fase;
            
            /*print++;
            if (print == 1)
            {
                system("clear");
                printf("\n x = %f", x);
                printf("\n T = %f", T);
                printf("\n samplePoint = %d", samplePoint);
                print = 0;
            }*/

            double angleA1 = (an[3] * M_PI / 180);
            double angleB1 = (an[4] * M_PI / 180);
            double angleC1 = (an[5] * M_PI / 180);

            double angleA2 = (an[0] * M_PI / 180);
            double angleB2 = (an[1] * M_PI / 180);
            double angleC2 = (an[2] * M_PI / 180);

            voltageA = vol10 * sqrt(2) * sin(x + angleA1) * 100;
            voltageB = vol20 * sqrt(2) * sin(x + angleB1) * 100;
            voltageC = vol30 * sqrt(2) * sin(x + angleC1) * 100;
            voltageN = voltageA + voltageB + voltageC;

            currentA = amp10 * sqrt(2) * sin(x + angleA2) * 1000;
            currentB = amp20 * sqrt(2) * sin(x + angleB2) * 1000;
            currentC = amp30 * sqrt(2) * sin(x + angleC2) * 1000;
            currentN = currentA + currentB + currentC;

            IedServer_lockDataModel(iedServer);

            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_I01ATCTR1_AmpSv_instMag_i, currentA);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_I01ATCTR1_AmpSv_q, q);
            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_I01BTCTR2_AmpSv_instMag_i, currentB);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_I01BTCTR2_AmpSv_q, q);
            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_I01CTCTR3_AmpSv_instMag_i, currentC);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_I01CTCTR3_AmpSv_q, q);
            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_I01NTCTR4_AmpSv_instMag_i, currentN);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_I01NTCTR4_AmpSv_q, q);

            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_U01ATVTR1_VolSv_instMag_i, voltageA);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_U01ATVTR1_VolSv_q, q);
            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_U01BTVTR2_VolSv_instMag_i, voltageB);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_U01BTVTR2_VolSv_q, q);
            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_U01CTVTR3_VolSv_instMag_i, voltageC);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_U01CTVTR3_VolSv_q, q);
            IedServer_updateInt32AttributeValue(iedServer, IEDMODEL_Mod3_MU2_U01NTVTR4_VolSv_instMag_i, voltageN);
            IedServer_updateQuality(iedServer, IEDMODEL_Mod3_MU2_U01NTVTR4_VolSv_q, q);

            IedServer_unlockDataModel(iedServer);

            if (svcbEnabled)
            {

                SVPublisher_ASDU_setINT32(asdu, amp1, currentA);
                SVPublisher_ASDU_setQuality(asdu, amp1q, q);
                SVPublisher_ASDU_setINT32(asdu, amp2, currentB);
                SVPublisher_ASDU_setQuality(asdu, amp2q, q);
                SVPublisher_ASDU_setINT32(asdu, amp3, currentC);
                SVPublisher_ASDU_setQuality(asdu, amp3q, q);
                SVPublisher_ASDU_setINT32(asdu, amp4, currentN);
                SVPublisher_ASDU_setQuality(asdu, amp4q, q);

                SVPublisher_ASDU_setINT32(asdu, vol1, voltageA);
                SVPublisher_ASDU_setQuality(asdu, vol1q, q);
                SVPublisher_ASDU_setINT32(asdu, vol2, voltageB);
                SVPublisher_ASDU_setQuality(asdu, vol2q, q);
                SVPublisher_ASDU_setINT32(asdu, vol3, voltageC);
                SVPublisher_ASDU_setQuality(asdu, vol3q, q);
                SVPublisher_ASDU_setINT32(asdu, vol4, voltageN);
                SVPublisher_ASDU_setQuality(asdu, vol4q, q);

                SVPublisher_ASDU_setRefrTmNs(asdu, inicio_ns + numero_amostra * 625000ULL / 3);

                SVPublisher_ASDU_setSmpCnt(asdu, (uint16_t)sampleCount);

                SVPublisher_publish(svPublisher);
            }

            sampleCount = ((sampleCount + 1) % 4800);

            fase += 2 * M_PI * frequencia * inter;
            if (fase >= 2 * M_PI)
                fase -= 2 * M_PI;

            

            numero_amostra++;
            esperar_amostra(inicio_envio, numero_amostra);
        }
    }
    else
    {
        printf("Cannot start SV publisher!\n");
    }

    /* stop MMS server - close TCP server socket and all client sockets */
    IedServer_stop(iedServer);

    /* Cleanup - free all resources */
    SVPublisher_destroy(svPublisher);
    IedServer_destroy(iedServer);

    return 0;
} /* main() */
