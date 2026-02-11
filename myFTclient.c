#include "header.h"


//funzione che controlla che sia arrivato il messaggio di ack, e chiude l'eventuale lettura del file aperto in caso di fallimento
void ricezioneAck1(int creaSocket, FILE* file){
    char ack[3];
    int byteLetti = recv(creaSocket, ack, 3,0);
    if (strcmp(ack,"ack")!=0){
        perror("Errore nella ricezione dell'ack");
        fclose(file);
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    return;
}


//funzione che controlla che sia arrivato il messaggio di ack
void ricezioneAck2(int creaSocket){
    char ack[3];
    int byteLetti = recv(creaSocket, ack, 3,0);
    if (strcmp(ack,"ack")!=0){
        perror("Errore nella ricezione dell'ack");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    return;
}


//prima funzione del client, che invia al server un file indicato con il pathClient, e salvato dal server nel pathServer
void Client1(char* indirizzoIP, char* porta, char* pathClient, char* pathServer){
    char buffer[LUNGHEZZA];
    memset(buffer, 0, sizeof(buffer));
    //procedura di creazione della socket
    int creaSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (creaSocket==-1){
        perror("Errore nella creazione della socket");
        exit(EXIT_FAILURE);
    }
    //configurazione della struct che servirà nella fase di connessione, con l'ndirizzo IP e numero di porta
    struct sockaddr_in indirizzoS;
    indirizzoS.sin_family = AF_INET;
    indirizzoS.sin_addr.s_addr = inet_addr(indirizzoIP);
    indirizzoS.sin_port = htons(atoi(porta));
    //connessione con il server
    if (connect(creaSocket, (struct sockaddr *)&indirizzoS, sizeof(indirizzoS))<0){
        perror("Errore nella fase di connessione con il server");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //invio al server il valore 1, che informa esso l'azione che deve svolgere, e funzione di ricezione di ack di conferma inviato dal server
    int byteInviati = send(creaSocket, "1", 1, 0);
    if (byteInviati < 0){
        perror("Errore nell'invio del comando");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    ricezioneAck2(creaSocket);
    //apertura in modalità di lettura il file di cui si manderà il contenuto
    FILE* file = fopen(pathClient, "rb");
    if (file==NULL){
        perror("Errore nell'apertura del file");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //invio del pathServer, in modo che il server sappia dove salvare i dati invati dal client, e funzione di ricezione di ack di conferma inviato dal server
    byteInviati = send(creaSocket, pathServer, strlen(pathServer), 0);
    if (byteInviati < 0){
        perror("Errore nell'invio del path");
        fclose(file);
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    ricezioneAck1(creaSocket, file);
    int byteLetti;
    //lettura e invio dei dati nel file, con conferma di ricezione dati ad ogni invio attraverso funzione di ricezione di ack di conferma inviato dal server
    while((byteLetti = fread(buffer, 1, LUNGHEZZA, file))>0){
        int grandezza = 0;
        if (strlen(buffer)>LUNGHEZZA){grandezza=LUNGHEZZA;}
        else{grandezza=strlen(buffer);}
        byteInviati = send(creaSocket, buffer, grandezza, 0);
        if (byteInviati < 0){
            perror("Errore nell'invio del file");
            fclose(file);
            close(creaSocket);
            exit(EXIT_FAILURE);
        }
        ricezioneAck1(creaSocket, file);
        memset(buffer, 0, sizeof(buffer));
    }
    //chiusura del file e della connessione e interruzione del programma client
    fclose(file);
    close(creaSocket);
    exit(EXIT_SUCCESS);
}


//seconda funzione del client, che riceve dal server un file indicato con il pathServer, e lo salva nel pathClient
void Client2(char* indirizzoIP, char* porta, char* pathServer, char* pathClient){
    //procedura di creazione della socket
    int creaSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (creaSocket==-1){
        perror("Errore nella creazione della socket");
        exit(EXIT_FAILURE);
    }
    //configurazione della struct che servirà nella fase di connessione, con l'ndirizzo IP e numero di porta
    struct sockaddr_in indirizzoS;
    indirizzoS.sin_family = AF_INET;
    indirizzoS.sin_addr.s_addr = inet_addr(indirizzoIP);
    indirizzoS.sin_port = htons(atoi(porta));
    //connessione con il server
    if (connect(creaSocket, (struct sockaddr *)&indirizzoS, sizeof(indirizzoS))<0){
        perror("Errore nella fase di connessione con il server");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //invio al server il valore 2, che informa esso l'azione che deve svolgere, e funzione di ricezione di ack di conferma inviato dal server
    int byteInviati = send(creaSocket, "2", 1, 0);
    if (byteInviati < 0){
        perror("Errore nell'invio del comando");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    ricezioneAck2(creaSocket);
    /*invio del pathServer, in modo che il server sappia dove si trova il file di cui deve mandare il contenuto, e funzione di ricezione di ack 
    di conferma inviato dal server*/
    byteInviati = send(creaSocket, pathServer, strlen(pathServer), 0);
    if (byteInviati < 0){
        perror("Errore nell'invio del path");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    ricezioneAck2(creaSocket);
    //apertura e inizializzazione del file
    FILE* file = fopen(pathClient, "wb");
    if (file==NULL){
        perror("Errore nell'apertura del file");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    fwrite("prova", 1, 0, file);
    fclose(file);
    file = fopen(pathClient, "ab");
    char buffer[LUNGHEZZA];
    int byteLetti = 0;
    //lettura dei dati inviati dal server e scrittura sul file aperto. Ad ogni operazione di lettura invia un ack per la conferma dell'operazione
    while (byteLetti = recv(creaSocket, buffer, LUNGHEZZA, 0) >0){
        int grandezza = 0;
        if (strlen(buffer)>LUNGHEZZA){grandezza=LUNGHEZZA;}
        else{grandezza=strlen(buffer);}
        fwrite(buffer, 1, grandezza, file);
        if (send(creaSocket,"ack", strlen("ack"),0)<0){
            perror("Errore nell'invio dell'ack");
            close(creaSocket);
            exit(EXIT_FAILURE);
        }
        memset(buffer, 0, sizeof(buffer));
    }
    if (byteLetti < 0){
        perror("Errore nella ricezione del file");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //chiusura del file e della connessione e interruzione del programma client
    fclose(file);
    close(creaSocket);
    exit(EXIT_SUCCESS);
}


//terza funzione del client, che riceve dal server una lista di nomi di file presenti nrl pathServer, e li stampa a schermo
void Client3(char* indirizzoIP, char* porta, char* pathServer){
    //procedura di creazione della socket
    int creaSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (creaSocket==-1){
        perror("Errore nella creazione della socket");
        exit(EXIT_FAILURE);
    }
    //configurazione della struct che servirà nella fase di connessione, con l'ndirizzo IP e numero di porta
    struct sockaddr_in indirizzoS;
    indirizzoS.sin_family = AF_INET;
    indirizzoS.sin_addr.s_addr = inet_addr(indirizzoIP);
    indirizzoS.sin_port = htons(atoi(porta));
    //connessione con il server
    if (connect(creaSocket, (struct sockaddr *)&indirizzoS, sizeof(indirizzoS))<0){
        perror("Errore nella fase di connessione con il server");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //invio al server il valore 3, che informa esso l'azione che deve svolgere, e funzione di ricezione di ack di conferma inviato dal server
    int byteInviati = send(creaSocket, "3", 1, 0);
    if (byteInviati < 0){
        perror("Errore nell'invio del comando");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    ricezioneAck2(creaSocket);
    /*invio del pathServer, in modo che il server sappia il path della directory da cui deve estrarre nomi dei file, e funzione di 
    ricezione di ack di conferma inviato dal server*/
    byteInviati = send(creaSocket, pathServer, strlen(pathServer), 0);
    if (byteInviati < 0){
        perror("Errore nell'invio del path");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    ricezioneAck2(creaSocket);
    char buffer[LUNGHEZZA];
    int byteLetti = 0;
    //legge e stampa a schermo i nomi di file inviati dal server. Ad ogni operazione di lettura invia un ack per la conferma dell'operazione
    while (byteLetti = recv(creaSocket, buffer, LUNGHEZZA, 0) >0){
        printf("%s\n", buffer);
        if (send(creaSocket,"ack", strlen("ack"),0)<0){
            perror("Errore nell'invio dell'ack");
            close(creaSocket);
            exit(EXIT_FAILURE);
        }
        memset(buffer, 0, sizeof(buffer));
    }
    if (byteLetti < 0){
        perror("Errore nella ricezione del file");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //chiusura della connessione e interruzione del programma client
    close(creaSocket);
    exit(EXIT_SUCCESS);
}


//main che reindirizza al programma client richiesto, con gli input raccolti
int main(int argc, char* argv[]){
    if (argc==10 && strcmp(argv[1],"-w")==0 && strcmp(argv[2],"-a")==0 && strcmp(argv[4],"-p")==0 && strcmp(argv[6],"-f")==0 && strcmp(argv[8],"-o")==0){Client1(argv[3], argv[5], argv[7], argv[9]);}
    else if (argc==8 && strcmp(argv[1],"-w")==0 && strcmp(argv[2],"-a")==0 && strcmp(argv[4],"-p")==0 && strcmp(argv[6],"-f")==0){Client1(argv[3], argv[5], argv[7], argv[7]);}
    else if (argc==10 && strcmp(argv[1],"-r")==0 && strcmp(argv[2],"-a")==0 && strcmp(argv[4],"-p")==0 && strcmp(argv[6],"-f")==0 && strcmp(argv[8],"-o")==0){Client2(argv[3], argv[5], argv[7], argv[9]);}
    else if (argc==8 && strcmp(argv[1],"-r")==0 && strcmp(argv[2],"-a")==0 && strcmp(argv[4],"-p")==0 && strcmp(argv[6],"-f")==0){Client2(argv[3], argv[5], argv[7], argv[7]);}
    else if (argc==8 && strcmp(argv[1],"-l")==0 && strcmp(argv[2],"-a")==0 && strcmp(argv[4],"-p")==0 && strcmp(argv[6],"-f")==0){Client3(argv[3], argv[5], argv[7]);}
    else{
        perror("Errore di scrittura, riprovare.\n");
        exit(EXIT_FAILURE);
    }
    return 1;
}