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
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

/* Definició de constants, p.e., XYZ                                      */

/* #define XYZ       1500                                                 */
#define IP_LONG 16
#define PORT_TIPIC 8000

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
  char TextRes[9999];
  int socket_client;

  char uri[200];
  char nom_fitxer[200]; // la mida daquest es aixo???...
  char esquema[100], nom_host[100];
  char IP_host[16];
  char fitxer[9999]; // el contingut aixi??
  int port, long_fit = 0;
  int resposta;

  int port_actual = -1;
  char host_actual[16] = "";
  /* Expressions, estructures de control, crides a funcions, etc.          */
  while (continuar) {

    printf("Entra una URI (format: \"pueb://nom_host(:port)/nom_fitxer\"): ");
    scanf("%s", uri);

    while (desferURI(uri, esquema, nom_host, &port, nom_fitxer) == -1) {
      printf("URI incorrecte!, torna a entrar (format: "
             "\"pueb://nom_host(:port)/nom_fitxer\"):");
      scanf("%s", uri);
    }

    DNSc_ResolDNSaIP(
        nom_host, IP_host,
        TextRes); // clar si falla... he de tenir alguna IP no?? o tornar a
                  // demanarr...... peroo clar pot fallar pq sha escrit alugn
                  // malament ooo pq es una ip en cmptes d un DNS....

    if (strcmp(IP_host, host_actual) || port != port_actual) {
      if (port_actual != -1) // vol dir que teniem alguna conexio feta...
        UEBc_TancaConnexio(socket_client, TextRes);
      socket_client = UEBc_DemanaConnexio(IP_host, port, TextRes);

      if (socket_client == -1) {
        printf("Error connexió: %s\n", TextRes);
        break;
      }
      strcpy(host_actual, IP_host);
      port_actual = port;
    }

    printf("\n");
    printf("Socket Servidor (@IP:#port): %s:%d\n", IP_host, port);
    printf("Nom fitxer: %s\n", nom_fitxer);
    printf("Socket Client: %d\n", socket_client);
    printf("\n");

    long_fit = strlen(nom_fitxer);
    double tempsTotal;
    struct timeval temps0, temps1;

    gettimeofday(&temps0, NULL);
    resposta =
        UEBc_ObteFitxer(socket_client, nom_fitxer, fitxer, &long_fit, TextRes);
    gettimeofday(&temps1, NULL);
    tempsTotal = (temps1.tv_sec - temps0.tv_sec) +
                 (double)(temps1.tv_usec - temps0.tv_usec) / 1000000;

    switch (resposta) {
    case 0:                    /* 0 si el fitxer existeix al servidor;  */
      fitxer[long_fit] = '\0'; // per no llegir brossa
      printf("Fitxer llegit: \n");
      write(STDOUT_FILENO, fitxer, long_fit);

      FILE *fp;
      fp = fopen(nom_fitxer + 1, "w"); // el +1 per no pillar la /
      if (fp == NULL) {
        break;
      }
      fwrite(fitxer, sizeof(char), long_fit, fp);
      fclose(fp);

      printf("\n Temps Total: %fs\n", tempsTotal);

      break;

    case 1: /*  1 la petició és ERRònia (p.e., el fitxer no existeix); */
      fitxer[long_fit] = '\0';
      printf("Petició Errònia: \n%s\n%s\n", fitxer, TextRes);
      break;

    case -1: /* -1 si hi ha un error a la interfície de sockets; */
      fitxer[long_fit] = '\0';
      printf("Error a la interfície de sockets: \n%s\n%s\n", fitxer, TextRes);
      break;

    case -2: /* -2 si protocol és incorrecte (longitud camps, tipus de peticio,
                etc.); */
      fitxer[long_fit] = '\0';
      printf("El protocol és incorrecte: \n%s\n%s\n", fitxer, TextRes);
      break;

    case -3: /* -3 si l'altra part tanca la connexió.*/
      fitxer[long_fit] = '\0';
      printf("El Servidor ha tancat la connexió: \n%s\n%s\n", fitxer, TextRes);
      break;
    }

    printf("\n VOLS DEMANAR UN ALTRE FITXER? (0:no | 1:si):");
    scanf("%d", &continuar);
  }

  if (UEBc_TancaConnexio(socket_client, TextRes) == -1) {
    printf("Error tancant socket: %s\n", TextRes);
  }

  return 0;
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
int desferURI(
    const char *uri, char *esq, char *nom_host, int *port,
    char *
        nom_fitx) { ///////////////////////////////////////////////////////////////////he
                    /// de tractar l'error de si no posar "pueb"...
  int nassignats;
  char port_str[100];

  strcpy(esq, "");
  strcpy(nom_host, "");
  strcpy(nom_fitx, "");

  /* Es prova una assignació de 4 valors */
  nassignats =
      sscanf(uri, "%[^:]://%[^:]:%[^/]%s", esq, nom_host, port_str, nom_fitx);

  /* URIs amb #port, p.e., esq://host:port/fitx, tindran 4 valors assignats */
  if (nassignats == 4) {
    *port = atoi(port_str);
    return nassignats;
  }

  /* URIs sense #port, p.e., esq://host/fitx, tindran 2 valors assignats; */
  /* llavors es fa port = 0 i ...                                         */
  if (nassignats == 2)
    *port = PORT_TIPIC;
  /* ... es prova una nova assignació, ara de 3 valors */
  nassignats = sscanf(uri, "%[^:]://%[^/]%s", esq, nom_host, nom_fitx);

  if (nassignats == 3)
    return nassignats;

  /* No s'han assignat ni 4 ni 3 parts de l'URI */
  return -1;
}
