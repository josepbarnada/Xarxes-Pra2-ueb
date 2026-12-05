/**************************************************************************/
/*                                                                        */
/* L'aplicació UEB amb sockets TCP/IP                                     */
/* Fitxer cliUEB.c que implementa la interfície aplicació-usuari          */
/* d'un client de l'aplicació UEB, sobre la capa d'aplicació de           */
/* (la part client de) UEB (fent crides a la interfície de la part        */
/* client de la capa UEB).                                                */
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

#include "p2-aDNSc.h"
#include "p2-aUEBc.h"
#include <stdio.h>

/* Definició de constants, p.e., XYZ                                      */
char IPloc[] = "127.0.0.1";
int portTCPloc = 0;

char TextRes[];

/* #define XYZ       1500                                                 */
#define IP_LONG 16

/* Declaració de funcions INTERNES, és a dir, funcions que es fan servir  */
/* només en aquest fitxer, p.e., int FuncioInterna(arg1, arg2...);        */
/* Les seves definicions es troben al final del fitxer però les seves     */
/* declaracions es troben a l'inici del fitxer (i així les funcions       */
/* són conegudes des de l'inici fins al final del fitxer).                */

/* int FuncioInterna(arg1, arg2...);                                      */

int desferURI(const char *uri, char *esq, char *nom_host, int *port,
              char *nom_fitx);

int main(int argc, char *argv[]) {
  /* Declaració de variables, p.e., int n;                                 */
  int continuar = 1;
  char IPser[IP_LONG] = "192.168.1.36";
  int portTCPser = 8000;
  int socket_client;
  char *fitxer;

  /* Expressions, estructures de control, crides a funcions, etc.          */
  while (continuar) {

    printf("Entra la IP del servidor: ");
    scanf("%s", IPser);

    printf("Entra el port del servidor: ");
    scanf("%d", &portTCPser);

    printf("Iniciant connexio al servidor %s amb port: %d\n", IPser,
           portTCPser);

    if (socket_client = UEBc_DemanaConnexio(IPloc, portTCPloc, TextRes) == -1) {
      // suposo qeu s'ha de fer algo itractar l'error...
      // ii tancar el socket cliento algo??
    }

    printf("\nClient (socket local):\n\tIP:\t%s\n\tPort:\t%d\n", IPloc,
           portTCPloc);
    printf("\nServer (socket remot):\n\tIP:\t%s\n\tPort:\t%d\n", IPser,
           portTCPser);

    printf("Demana un fitxer: ");
    scanf("%s", fitxer);

    printf("Fitxer llegit: %s\n", fitxer);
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

/* Desfà l'URI "uri" en les seves parts: l'esquema (protocol) "esq", el   */
/* nom DNS (o l'@IP) "nom_host", el número de port "port" i el nom del    */
/* fitxer "nom_fitxer".                                                   */
/*                                                                        */
/* L'URI ha de tenir la forma "esq://nom_host:port/nom_fitxer" o bé       */
/* sense el número de port "esq://nom_host/nom_fitxer", i llavors port    */
/* s'emplena amb el valor 0.                                              */
/*                                                                        */
/* "uri", "esq", "nom_host" i "nom_fitxer" són "strings" de C (vector de  */
/* chars imprimibles acabat en '\0') d'una longitud suficient.            */
/*                                                                        */
/* Retorna:                                                               */
/*  el nombre de parts de l'URI que s'han assignat, 4 si l'URI tenia      */
/*  número de port o 3 si no en tenia.                                    */
/*  -1 en la resta de casos.                                              */
int desferURI(const char *uri, char *esq, char *nom_host, int *port,
              char *nom_fitx) {
  return 0;
}
