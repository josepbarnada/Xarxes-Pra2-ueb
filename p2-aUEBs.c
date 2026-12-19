/**************************************************************************/
/*                                                                        */
/* L'aplicació UEB amb sockets TCP/IP                                     */
/* Fitxer aUEB.c que implementa la capa d'aplicació de UEB, sobre la      */
/* cap de transport TCP (fent crides a la "nova" interfície de la         */
/* capa TCP o "nova" interfície de sockets TCP), en la part servidora.    */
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
#include "p2-tTCP.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

/* Definició de constants, p.e., XYZ                                      */

/* #define XYZ       1500                                                 */
#define OBT "OBT"
#define COR "COR"
#define ERR "ERR"

#define IP_LONG 16
#define MAX_PATH_LENGTH 256

char IP[IP_LONG] = "0.0.0.0";
static int port;
static char pathCarpeta[MAX_PATH_LENGTH];

/* Declaració de funcions INTERNES, és a dir, funcions que es fan servir  */
/* només en aquest fitxer, p.e., int FuncioInterna(arg1, arg2...);        */
/* Les seves definicions es troben al final del fitxer però les seves     */
/* declaracions es troben a l'inici del fitxer (i així les funcions       */
/* són conegudes des de l'inici fins al final del fitxer).                */

/* int FuncioInterna(arg1, arg2...);                                      */

int ConstiEnvMis(int SckCon, const char *tipus, const char *info1, int long1,
                 double *tempsEnviament, double *velocitatEnviament);
int RepiDesconstMis(int SckCon, char *tipus, char *info1, int *long1);

/* Definició de funcions EXTERNES, és a dir, funcions que es criden des   */
/* d'altres fitxers, p.e., int UEBs_FuncioExterna(arg1, arg2...) { }      */
/* En termes de capes de l'aplicació, aquest conjunt de funcions externes */
/* formen la interfície de la capa UEB, en la part client.                */

/* Descripció de la funció, dels arguments, valors de retorn, etc.        */
/* int UEBs_FuncioExterna(arg1, arg2...)
{

} */

/* Inicia el S UEB: crea un nou socket TCP "servidor" a una @IP local     */
/* qualsevol i al #port TCP “portTCPser”. Escriu l'identificador del      */
/* socket creat a "SckEsc".                                               */
/* Escriu un text que descriu el resultat de la funció a "TextRes".       */
/*                                                                        */
/* "TextRes" és un "string" de C (vector de chars imprimibles acabat en   */
/* '\0') d'una longitud màxima de 200 chars (incloent '\0').              */
/*                                                                        */
/* Retorna:                                                               */
/*  0 si tot va bé;                                                       */
/* -1 si hi ha un error en la interfície de sockets.                      */
int UEBs_IniciaServ(int *SckEsc, int portTCPser, char *path, char *TextRes) {
  int res;
  int err;

  res = TCP_CreaSockServidor(IP, portTCPser);
  if (res == -1) {
    sprintf(TextRes, "TCP_CreaSockServidor(): errno: %d, %s", err,
            T_ObteTextRes(&err));
    return -1;
  } else {
    sprintf(TextRes, "Tot bé");
    *SckEsc = res;
    port = portTCPser;
    strcpy(pathCarpeta, path);
    return 0;
  }
}

/* Accepta una connexió d'un C UEB que arriba a través del socket TCP     */
/* "servidor" d'identificador "SckEsc".                                   */
/* Escriu un text que descriu el resultat de la funció a "TextRes".       */
/*                                                                        */
/* "TextRes" és un "string" de C (vector de chars imprimibles acabat en   */
/* '\0') d'una longitud màxima de 200 chars (incloent '\0').              */
/*                                                                        */
/* Retorna:                                                               */
/*  l'identificador del socket TCP connectat si tot va bé;                */
/* -1 si hi ha un error a la interfície de sockets.                       */
int UEBs_AcceptaConnexio(int SckEsc, char *TextRes) {
  int res;
  int err;

  res = TCP_AcceptaConnexio(SckEsc, IP, &port);

  if (res == -1) {
    sprintf(TextRes, "TCP_AcceptaConnexio(): errno: %d, %s", err,
            T_ObteTextRes(&err));
    return -1;
  } else {
    sprintf(TextRes, "Tot bé");
    return res;
  }
}

/* Serveix una petició UEB d'un C a través de la connexió TCP             */
/* d'identificador "SckCon". A "TipusPeticio" hi escriu el tipus de       */
/* petició (p.e., OBT) i a "NomFitx" el nom del fitxer de la petició.     */
/* Escriu un text que descriu el resultat de la funció a "TextRes".       */
/*                                                                        */
/* "TipusPeticio" és un "string" de C (vector de chars imprimibles acabat */
/* en '\0') d'una longitud de 4 chars (incloent '\0').                    */
/* "NomFitx" és un "string" de C (vector de chars imprimibles acabat en   */
/* '\0') d'una longitud <= 10000 chars (incloent '\0').                   */
/* "TextRes" és un "string" de C (vector de chars imprimibles acabat en   */
/* '\0') d'una longitud màxima de 200 chars (incloent '\0').              */
/*                                                                        */
/* Retorna:                                                               */
/*  0 si el fitxer existeix al servidor;                                  */
/*  1 la petició és ERRònia (p.e., el fitxer no existeix);                */
/* -1 si hi ha un error a la interfície de sockets;                       */
/* -2 si protocol és incorrecte (longitud camps, tipus de peticio, etc.); */
/* -3 si l'altra part tanca la connexió;                                  */
/* -4 si hi ha problemes amb el fitxer de la petició (p.e., nomfitxer no  */
/*  comença per /, fitxer no es pot llegir, fitxer massa gran, etc.).     */
int UEBs_ServeixPeticio(int SckCon, char *TipusPeticio, char *NomFitx,
                        double *tempsEnviament, double *velocitatEnviament,
                        char *TextRes) {
  char tipus[3];

  char info1[9999];
  char info2[9999];

  int long1;
  int long2 = 0;

  int err;
  int res;

  FILE *fp;
  int c;

  res = RepiDesconstMis(SckCon, tipus, info1, &long1);
  if (res == -3) {
    sprintf(TextRes,
            "RepiDesconstMis(): Num Error: %d, client a tancat la connexió",
            res);
    return -3;
  } else if (res == -2 || memcmp(tipus, OBT, 3) != 0) {
    sprintf(TextRes, "RepiDesconstMis(): Num Error: %d, protocol incorrecta",
            res);
    return -2;
  } else if (res == -1) {
    sprintf(
        TextRes,
        "RepiDesconstMis(): Num Error: %d, error de sockets:\n\tErrno: %d, %s",
        res, err, T_ObteTextRes(&err));
  }

  memcpy(TipusPeticio, tipus, 3);
  TipusPeticio[4] = '\0';
  memcpy(NomFitx, info1, long1);

  if (NomFitx[0] != '/') {
    ConstiEnvMis(SckCon, ERR, "3 nom fitxer no comença per /", 31,
                 tempsEnviament, velocitatEnviament);
    sprintf(TextRes, "Num Error: -4, nom fitxer no comença per /");
    return -4;
  }

  // Mirar si el fitxer existeix i enviarlo al client
  char path[512];

  sprintf(path, "%s%s", pathCarpeta, NomFitx);

  fp = fopen(path, "r");
  if (fp == NULL) {
    // TODO: Millorar la construccio del missatge d'error
    ConstiEnvMis(SckCon, ERR, "1 fitxer no trobat", 19, tempsEnviament,
                 velocitatEnviament);
    sprintf(TextRes, "Num Error: 1, fitxer no trobat");
    return 1;
  }

  while ((c = fgetc(fp)) != EOF) {
    info2[long2] = c;
    long2++;
    if (long2 > 9999) {
      ConstiEnvMis(SckCon, ERR, "2 fitxer massa gran", 20, tempsEnviament,
                   velocitatEnviament);
      sprintf(TextRes, "Num Error: -4, fitxer massa gran");
      fclose(fp);
      return -4;
    }
  }
  fclose(fp);

  res = ConstiEnvMis(SckCon, COR, info2, long2, tempsEnviament,
                     velocitatEnviament);

  if (res == -2) {
    sprintf(TextRes, "RepiDesconstMis(): Num Error: %d, protocol incorrecta",
            res);
    return -2;
  } else if (res == -1) {
    sprintf(
        TextRes,
        "RepiDesconstMis(): Num Error: %d, error de sockets:\n\tErrno: %d, %s",
        res, err, T_ObteTextRes(&err));
  }

  sprintf(TextRes, "Petició servida correctament");

  return 0;
}

/* Tanca la connexió TCP d'identificador "SckCon".                        */
/* Escriu un text que descriu el resultat de la funció a "TextRes".       */
/*                                                                        */
/* "TextRes" és un "string" de C (vector de chars imprimibles acabat en   */
/* '\0') d'una longitud màxima de 200 chars (incloent '\0').              */
/*                                                                        */
/* Retorna:                                                               */
/*   0 si tot va bé;                                                      */
/*  -1 si hi ha un error a la interfície de sockets.                      */
int UEBs_TancaConnexio(int SckCon, char *TextRes) {
  int res;
  int err;

  res = TCP_TancaSock(SckCon);

  if (res == -1) {
    sprintf(TextRes, "TCP_TancaSock(): errno: %d, %s", err,
            T_ObteTextRes(&err));
    return -1;
  } else {
    sprintf(TextRes, "Tot bé");
    return 0;
  }
}

/* Donat el socket TCP “connectat” d’identificador “SckCon”, troba        */
/* l’adreça del socket local, omplint “IPloc” i “portTCPloc” amb          */
/* respectivament, la seva @IP i #port TCP, i troba l'adreça del socket   */
/* remot amb qui està connectat, omplint “IPrem” i  “portTCPrem” amb      */
/* respectivament, la seva @IP i #port TCP.                               */
/* Escriu un text que descriu el resultat de la funció a "TextRes".       */
/*                                                                        */
/* "IPloc" i "IPrem" són "strings" de C (vector de chars imprimibles      */
/* acabats en '\0') d'una longitud màxima de 16 chars (incloent '\0').    */
/* "TextRes" és un "string" de C (vector de chars imprimibles acabat en   */
/* '\0') d'una longitud màxima de 200 chars (incloent '\0').              */
/*                                                                        */
/* Retorna:                                                               */
/*   0 si tot va bé;                                                      */
/*  -1 si hi ha un error a la interfície de sockets.                      */
int UEBs_TrobaAdrSckConnexio(int SckCon, char *IPloc, int *portTCPloc,
                             char *IPrem, int *portTCPrem, char *TextRes) {
  int res;
  int err;

  res = TCP_TrobaAdrSockLoc(SckCon, IPloc, portTCPloc);

  if (res == -1) {
    sprintf(TextRes, "TCP_TrobaAdrSockLoc(): errno: %d, %s", err,
            T_ObteTextRes(&err));
    return -1;
  }

  res = TCP_TrobaAdrSockRem(SckCon, IPrem, portTCPrem);

  if (res == -1) {
    sprintf(TextRes, "TCP_TrobaAdrSockRem(): errno: %d, %s", err,
            T_ObteTextRes(&err));
    return -1;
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

/* "Construeix" un missatge de PUEB a partir dels seus camps tipus,       */
/* long1 i info1, escrits, respectivament a "tipus", "long1" i "info1"    */
/* (que té una longitud de "long1" bytes), i l'envia a través del         */
/* socket TCP “connectat” d’identificador “SckCon”.                       */
/*                                                                        */
/* "tipus" és un "string" de C (vector de chars imprimibles acabat en     */
/* '\0') d'una longitud de 4 chars (incloent '\0').                       */
/* "info1" és un vector de chars (bytes) qualsevol (recordeu que en C,    */
/* un char és un enter de 8 bits) d'una longitud <= 9999 bytes.           */
/*                                                                        */
/* Retorna:                                                               */
/*  0 si tot va bé;                                                       */
/* -1 si hi ha un error a la interfície de sockets;                       */
/* -2 si protocol és incorrecte (longitud camps, tipus de peticio).       */
int ConstiEnvMis(int SckCon, const char *tipus, const char *info1, int long1,
                 double *tempsEnviament, double *velocitatEnviament) {
  char missatge[10006];
  char mida[5];
  int midaPUEB = 0;
  int enviat;

  if (long1 > 9999) {
    return -2;
  }

  if (memcmp(tipus, OBT, 3) != 0 && memcmp(tipus, COR, 3) != 0 &&
      memcmp(tipus, ERR, 3) != 0) {
    return -2;
  }

  sprintf(mida, "%04d", long1);

  memcpy(missatge, tipus, 3);
  memcpy(missatge + 3, mida, 4);
  memcpy(missatge + 7, info1, long1);

  midaPUEB = 3 + 4 + long1;

  struct timeval temps0, temps1;

  gettimeofday(&temps0, NULL);
  enviat = TCP_Envia(SckCon, missatge, midaPUEB);
  gettimeofday(&temps1, NULL);

  *tempsEnviament = (temps1.tv_sec - temps0.tv_sec) +
                    (double)(temps1.tv_usec - temps0.tv_usec) / 1000000;
  *velocitatEnviament = (double)((double)midaPUEB * 8 / *tempsEnviament);

  if (enviat == -1) {
    return -1;
  }

  return 0;
}

/* Rep a través del socket TCP “connectat” d’identificador “SckCon” un    */
/* missatge de PUEB i el "desconstrueix", és a dir, obté els seus camps   */
/* tipus, long1 i info1, que escriu, respectivament a "tipus", "long1"    */
/* i "info1" (que té una longitud de "long1" bytes).                      */
/*                                                                        */
/* "tipus" és un "string" de C (vector de chars imprimibles acabat en     */
/* '\0') d'una longitud de 4 chars (incloent '\0').                       */
/* "info1" és un vector de chars (bytes) qualsevol (recordeu que en C,    */
/* un char és un enter de 8 bits) d'una longitud <= 9999 bytes.           */
/*                                                                        */
/* Retorna:                                                               */
/*  0 si tot va bé,                                                       */
/* -1 si hi ha un error a la interfície de sockets;                       */
/* -2 si protocol és incorrecte (longitud camps, tipus de peticio);       */
/* -3 si l'altra part tanca la connexió.                                  */
int RepiDesconstMis(int SckCon, char *tipus, char *info1, int *long1) {
  int rebut;
  char mida[5];

  rebut = TCP_Rep(SckCon, tipus, 3);

  if (rebut == 0) {
    return -3;
  } else if (rebut == -1) {
    return -1;
  }

  // Comprobar el tipus
  if (memcmp(tipus, OBT, 3) != 0 && memcmp(tipus, COR, 3) != 0 &&
      memcmp(tipus, ERR, 3) != 0) {
    return -2;
  }

  rebut = TCP_Rep(SckCon, mida, 4);
  if (rebut == 0) {
    return -3;
  } else if (rebut == -1) {
    return -1;
  }

  mida[4] = '\0';
  *long1 = atoi(mida);
  if (*long1 < 0 || *long1 > 9999) {
    return -2;
  }

  rebut = TCP_Rep(SckCon, info1, *long1);

  if (rebut == 0) {
    return -3;
  } else if (rebut == -1) {
    return -1;
  }

  return 0;
}
