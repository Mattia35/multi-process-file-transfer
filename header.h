#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <dirent.h>
#include <sys/wait.h>
#include <sys/file.h>
#include <semaphore.h>
#include <sys/socket.h>

#define LUNGHEZZA 4096

//funzioni usate sia da client che da server
void ricezioneAck1(int creaSocket, FILE* file);
void ricezioneAck2(int creaSocket);
//funzioni usate dal server
void conversioneCaratteri(char* pathSemaforo);
void ricezioneAck3(int creaSocket, DIR* directory);
void ricezioneFile(int nuovaSocket, int creaSocket, char* rootDirectory);
void invioFile(int nuovaSocket, int creaSocket, char* rootDirectory);
void listaFile(int nuovaSocket, int creaSocket, char* rootDirectory);
void Server( char* indirizzoIP, char* porta, char* rootDirectory);
//funzioni usate dal client
void Client1(char* indirizzoIP, char* porta, char* pathClient, char* pathServer);
void Client2(char* indirizzoIP, char* porta, char* pathServer, char* pathClient);
void Client3(char* indirizzoIP, char* porta, char* pathServer);