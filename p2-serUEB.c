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

/* Definició de constants, p.e., XYZ                                      */

/* #define XYZ       1500                                                 */
#define CONFIG_PATH "p2-serUEB.cfg"
#define CONFIG_NUM_PORT_VARIABLE "numportTCP"

static int port;

/* Declaració de funcions INTERNES, és a dir, funcions que es fan servir  */
/* només en aquest fitxer, p.e., int FuncioInterna(arg1, arg2...);        */
/* Les seves definicions es troben al final del fitxer però les seves     */
/* declaracions es troben a l'inici del fitxer (i així les funcions       */
/* són conegudes des de l'inici fins al final del fitxer).                */

/* int FuncioInterna(arg1, arg2...);                                      */

int carregaConfiguracio();

int main(int argc, char *argv[]) {
  /* Declaració de variables, p.e., int n;                                 */
  int res;
  char TextRes[200];
  int socketServidor;
  int socketClient;

  /* Expressions, estructures de control, crides a funcions, etc.          */
  res = carregaConfiguracio();
  if (res == -1) {
    printf("Error carregant la configuració.\n");
    return -1;
  }

  res = UEBs_IniciaServ(&socketServidor, port, TextRes);
  printf("Servidor iniciat | Port: %d\n", port);

  while (1) {
    socketClient = UEBs_AcceptaConnexio(socketServidor, TextRes);
    if (socketClient == -1) {
      printf("Error acceptant connexió del client:\n%s\n", TextRes);
      continue;
    }

    while (1) {
      char tipus[3];
      char info[9999];
      res = UEBs_ServeixPeticio(socketClient, tipus, info, TextRes);

      if (res == -3) {
        printf("El client ha tancat la connexio.\n");
        break;
      }
      if (res < 0) {
        printf("Error (%d) servint petició:\n%s\n", res, TextRes);
      }

      printf("Missatge rebut:\n");
      printf("\tTipus: %s\n", tipus);
      printf("\tInfo: %s\n", info);

      if (res == 0) {
        printf("Missatge correcta\n");
      } else if (res == 1) {
        printf("Missatge incorrecta\n");
      }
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
  }

  return 0;
}
