/**************************************************************************/
/*                                                                        */
/* L'aplicació UEB amb sockets TCP/IP                                     */
/* Fitxer serUEB.c que implementa la interfície aplicació-administrador   */
/* d'un servidor de l'aplicació UEB, sobre la capa d'aplicació de         */
/* (la part servidora de) UEB (fent crides a la interfície de la part     */
/* servidora de la capa UEB).                                             */
/*                                                                        */
/* Autors:                                                                */
/* Data:                                                                  */
/*                                                                        */
/**************************************************************************/

/* Inclusió de llibreries, p.e. #include <stdio.h> o #include "meu.h"     */
/*  (si les funcions externes es cridessin entre elles, faria falta fer   */
/*   un #include del propi fitxer capçalera)                              */

/* #include <stdio.h>                                                     */
/* #include "meu.h"                                                       */

#include "p2-aUEBs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Definició de constants, p.e., XYZ                                      */

/* #define XYZ       1500                                                 */
#define CONFIG_PATH "p2-serUEB.cfg"
#define CONFIG_NUM_PORT_VARIABLE "numportTCP"
#define CONFIG_PATH_VARIABLE "Arrel"

#define IP_LONG 16
#define MAX_PATH_LENGTH 256

static int port;
static char path[MAX_PATH_LENGTH];

/* Declaració de funcions INTERNES, és a dir, funcions que es fan servir  */
/* només en aquest fitxer, p.e., int FuncioInterna(arg1, arg2...);        */
/* Les seves definicions es troben al final del fitxer però les seves     */
/* declaracions es troben a l'inici del fitxer (i així les funcions       */
/* són conegudes des de l'inici fins al final del fitxer).                */

/* int FuncioInterna(arg1, arg2...);                                      */

void mostrarPeticio(char *tipus, char *info, int resPeticio,
                    char *TextResPeticio, int socketClient, int socketServidor);
int carregaConfiguracio();
int log(char *msg);

int main(int argc, char *argv[]) {
  /* Declaració de variables, p.e., int n;                                 */
  int res;
  char TextRes[200];
  int socketServidor;
  int socketClient;
  char msg[1000];

  /* Expressions, estructures de control, crides a funcions, etc.          */
  res = carregaConfiguracio();
  if (res == -1) {
    log("Error carregant la configuració.\n");
    return -1;
  }

  res = UEBs_IniciaServ(&socketServidor, port, path, TextRes);

  sprintf(msg, "Servidor iniciat | Port: %d\n", port);
  log(msg);

  while (1) {
    socketClient = UEBs_AcceptaConnexio(socketServidor, TextRes);
    if (socketClient == -1) {
      sprintf(msg, "Error acceptant connexió del client:\n%s\n", TextRes);
      log(msg);
      continue;
    }

    while (1) {
      char tipus[4] = {0};
      char info[9999] = {0};
      double tempsEnviament, velocitatEnviament;

      res = UEBs_ServeixPeticio(socketClient, tipus, info, &tempsEnviament,
                                &velocitatEnviament, TextRes);

      if (res == -3) {
        log("El client ha tancat la connexio.\n");
        break;
      }

      mostrarPeticio(tipus, info, res, TextRes, socketClient, socketServidor);
      sprintf(msg, "Temps enviament: %fs\nVelocitat enviament: %f bits/s\n",
              tempsEnviament, velocitatEnviament);
      log(msg);
    }
    res = UEBs_TancaConnexio(socketClient, TextRes);
  }
}

/* Definició de funcions INTERNES, és a dir, funcions que es fan servir   */
/* només en aquest fitxer, p.e., int FuncioInterna(arg1, arg2...) { }     */
/* Les seves definicions es troben al final del fitxer però les seves     */
/* declaracions es troben a l'inici del fitxer (i així les funcions       */
/* són conegudes des de l'inici fins al final del fitxer).                */

/* Descripció de la funció, dels arguments, valors de retorn, etc.        */
/* int FuncioInterna(arg1, arg2...)
{

} */

// Funcio per mostrar l'estat d'una petició.
// Mostra el missatge que ha rebut el servidor (tipus i info)
// Mostra les adreces del servidor (socket, ip, port)
// Mostra les adreces del client (socket, ip, port)
void mostrarPeticio(char *tipus, char *info, int resPeticio,
                    char *TextResPeticio, int socketClient,
                    int socketServidor) {
  char IPser[IP_LONG];
  char IPcli[IP_LONG];

  int portSer;
  int portCli;

  char TextRes[200];
  int res;

  char msg[1000];

  res = UEBs_TrobaAdrSckConnexio(socketClient, IPser, &portSer, IPcli, &portCli,
                                 TextRes);

  if (res == -1) {
    sprintf(msg, "Error trobant adreces sockets:\n%s\n", TextRes);
    log(msg);
  } else {

    sprintf(msg, "obtenir %s; %d(%s:%d); %d(%s:%d); %s\n", info, socketServidor,
            IPser, portSer, socketClient, IPcli, portCli, TextResPeticio);
    log(msg);
  }
}

// Mostra el missatge per pantalla i també el guarda en el log.
// Retorna:
//  0 si tot va bé.
//  -1 en cas de no poder obrir el fitxer.
//  -2 en cas d'error al escriure el missatge.
int log(char *msg) {
  FILE *fp;

  printf("%s\n", msg);

  fp = fopen("serUEB.log", "a");
  if (fp == NULL) {
    return -1;
  }

  int n = fwrite(msg, sizeof(char), strlen(msg), fp);

  if (n != strlen(msg)) {
    return -2;
  }

  fclose(fp);

  return 0;
}

// Funció per carregar la configuració del servidor
// llegeix el fitxer p2-serUEB.cfg i carrega la seva informació
// retorna 0 si tot va bé
// retorna -1 si hi ha errors
int carregaConfiguracio() {
  FILE *configFP;
  char linea[100];
  char variable[100];
  char valor[100];

  configFP = fopen(CONFIG_PATH, "r");

  if (configFP == NULL) {
    return -1;
  }

  while (fgets(linea, 100, configFP) != NULL) {
    sscanf(linea, "%s %s", variable, valor);

    if (strcmp(variable, CONFIG_NUM_PORT_VARIABLE) == 0) {
      port = atoi(valor);
    }
    if (strcmp(variable, CONFIG_PATH_VARIABLE) == 0) {
      strcpy(path, valor);
    }
  }

  return 0;
}
