#include "header.h"


//funzione che converte i caratteri '/' di una directory in '_'
void conversioneCaratteri(char* pathSemaforo){
    while (*pathSemaforo!='\0'){
        if (*pathSemaforo=='/'){
            *pathSemaforo='_';
        }
        pathSemaforo++;
    }
}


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


//funzione che controlla che sia arrivato il messaggio di ack, e chiude l'eventuale lettura della directory aperta in caso di fallimento
void ricezioneAck3(int creaSocket, DIR* directory){
    char ack[3];
    int byteLetti = recv(creaSocket, ack, 3,0);
    if (strcmp(ack,"ack")!=0){
        perror("Errore nella ricezione dell'ack");
        closedir(directory);
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    return;
}



//primo caso del server. Funzione che riceve i dati dal client e li trascrive nella directory specificata dal mittente, all'interno della  root directory
void ricezioneFile(int nuovaSocket, int creaSocket, char* rootDirectory){
    char pathRicevuto[LUNGHEZZA];
    //il server riceve il path del file che salverà
    int byteLetti = recv(nuovaSocket, pathRicevuto, LUNGHEZZA,0);
    if (byteLetti<0){
        perror("Errore nella ricezione del path richiesto");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    //invia un ack di corretto ricevimento
    if (send(nuovaSocket,"ack", strlen("ack"),0)<0){
        perror("Errore nell'invio dell'ack");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    //elaborazione del path ricevuto insieme alla rootDirectory
    int lunghezzaPath = strlen(rootDirectory)+strlen(pathRicevuto)+1;
    char pathFinale[lunghezzaPath];
    strcat(pathFinale, rootDirectory);
    if (rootDirectory[strlen(rootDirectory)-1]!='/' && pathRicevuto[0]!='/'){strcat(pathFinale,"/");}
    strcat(pathFinale, pathRicevuto);
    if (pathFinale[strlen(pathFinale)-1]=='/'){pathFinale[strlen(pathFinale)-1]='\0';}
    char pathSemaforo[strlen(pathFinale)];
    //creazione o accesso al semaforo, per garantire privilegio di accesso su tale path
    strcpy(pathSemaforo, pathFinale);
    conversioneCaratteri(pathSemaforo);
    char semaforo[500];
    snprintf(semaforo, sizeof(semaforo), "semaforo%s", pathSemaforo);
    sem_t *semaphore= sem_open(semaforo, O_CREAT, 0644, 1);
    if (semaphore==SEM_FAILED){
        perror("Errore nell'apertura di un semaforo");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    sem_wait(semaphore);
    //apertura e inizializzazione del file
    FILE* file = fopen(pathFinale, "wb");
    if (file==NULL){
        perror("Errore nell'apertura del file");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    fwrite("prova", 1, 0, file);
    fclose(file);
    file = fopen(pathFinale, "ab");
    char buffer[LUNGHEZZA];
    //lettura dei dati inviati dal client e scrittura sul file aperto. Ad ogni operazione di lettura invia un ack per la conferma dell'operazione
    while (byteLetti = recv(nuovaSocket, buffer, LUNGHEZZA, 0) >0){
        int grandezza = 0;
        if (strlen(buffer)>LUNGHEZZA){grandezza=LUNGHEZZA;}
        else{grandezza=strlen(buffer);}
        fwrite(buffer, 1, grandezza, file);
        if (send(nuovaSocket,"ack", strlen("ack"),0)<0){
            perror("Errore nell'invio dell'ack");
            close(creaSocket);
            close(nuovaSocket);
            exit(EXIT_FAILURE);
        }
        memset(buffer, 0, sizeof(buffer));
    }
    if (byteLetti < 0){
        perror("Errore nella ricezione del file");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    //chiusura del processo
    fclose(file);
    sem_post(semaphore),
    close(nuovaSocket);
    exit(EXIT_SUCCESS);
}


//secondo caso del server. Funzione che invia i dati di un file specifico in una directory (interna alla root directory) richiesto dal client
void invioFile(int nuovaSocket, int creaSocket, char* rootDirectory){
    char pathRicevuto[LUNGHEZZA];
    //il server riceve il path del file che invierà
    int byteLetti = recv(nuovaSocket, pathRicevuto, LUNGHEZZA,0);
    if (byteLetti<0){
        perror("Errore nella ricezione del path richiesto");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    //invia un ack di conferma che il path sia arrivato
    if (send(nuovaSocket,"ack", strlen("ack"),0)<0){
        perror("Errore nell'invio dell'ack");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    //elaborazione del path ricevuto insieme alla rootDirectory
    int lunghezzaPath = strlen(rootDirectory)+strlen(pathRicevuto)+1;
    char pathFinale[lunghezzaPath];
    strcat(pathFinale, rootDirectory);
    if (rootDirectory[strlen(rootDirectory)-1]!='/' && pathRicevuto[0]!='/'){strcat(pathFinale,"/");}
    strcat(pathFinale, pathRicevuto);
    if (pathFinale[strlen(pathFinale)-1]=='/'){pathFinale[strlen(pathFinale)-1]='\0';}
    //creazione o accesso al semaforo, per garantire privilegio di accesso su tale path
    char pathSemaforo[strlen(pathFinale)];
    strcpy(pathSemaforo, pathFinale);
    conversioneCaratteri(pathSemaforo);
    char semaforo[500];
    snprintf(semaforo, sizeof(semaforo), "/semaforo_%s", pathSemaforo);
    sem_t *semaphore= sem_open(semaforo, O_CREAT, 0644, 1);
    if (semaphore==SEM_FAILED){
        perror("Errore nell'apertura di un semaforo");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    sem_wait(semaphore);
    //apertura del file in lettura
    FILE* file = fopen(pathFinale, "rb");
    if (file==NULL){
        perror("Errore nell'apertura del file");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    char buffer[LUNGHEZZA];
    memset(buffer, 0, sizeof(buffer));
    //invio dei dati e, ad ogni buffer inviato, funzione di controllo di ricezione del client, che invia un ack di conferma
    while((byteLetti = fread(buffer, 1, LUNGHEZZA, file))>0){
        int grandezza = 0;
        if (strlen(buffer)>LUNGHEZZA){grandezza=LUNGHEZZA;}
        else{grandezza=strlen(buffer);}
        int byteInviati = send(nuovaSocket, buffer, grandezza, 0);
        if (byteInviati < 0){
            perror("Errore nell'invio del file");
            fclose(file);
            close(creaSocket);
            close(nuovaSocket);
            exit(EXIT_FAILURE);
        }
        ricezioneAck1(nuovaSocket, file);
        memset(buffer, 0, sizeof(buffer));
    }
    //chiusura del processo
    fclose(file);
    sem_post(semaphore),
    close(nuovaSocket);
    exit(EXIT_SUCCESS);
}


//terzo caso del server. Funzione che invia i nomi dei file e cartelle che si trovano nella directory (interna alla root directory) richiesta dal client
void listaFile(int nuovaSocket, int creaSocket, char* rootDirectory){
    char pathRicevuto[LUNGHEZZA];
    //il server riceve il path della directory da dove dovrà estrarre i nomi di file e cartelle da inviare
    int byteLetti = recv(nuovaSocket, pathRicevuto, LUNGHEZZA,0);
    if (byteLetti<0){
        perror("Errore nella ricezione del path richiesto");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    //invia un ack di conferma che il path sia arrivato
    if (send(nuovaSocket,"ack", strlen("ack"),0)<0){
        perror("Errore nell'invio dell'ack");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    //elaborazione del path ricevuto insieme alla rootDirectory
    int lunghezzaPath = strlen(rootDirectory)+strlen(pathRicevuto)+1;
    char pathFinale[lunghezzaPath];
    strcat(pathFinale, rootDirectory);
    if (rootDirectory[strlen(rootDirectory)-1]!='/' && pathRicevuto[0]!='/'){strcat(pathFinale,"/");}
    strcat(pathFinale, pathRicevuto);
    if (pathFinale[strlen(pathFinale)-1]=='/'){pathFinale[strlen(pathFinale)-1]='\0';}
    //creazione o accesso al semaforo, per garantire privilegio di accesso su tale path
    char pathSemaforo[strlen(pathFinale)];
    strcpy(pathSemaforo, pathFinale);
    conversioneCaratteri(pathSemaforo);
    char semaforo[500];
    snprintf(semaforo, sizeof(semaforo), "semaforo%s", pathSemaforo);
    sem_t *semaphore= sem_open(semaforo, O_CREAT, 0644, 1);
    if (semaphore==SEM_FAILED){
        perror("Errore nell'apertura di un semaforo");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    sem_wait(semaphore);
    //apertura della directory
    DIR* directory;
    struct dirent* strdirectory;
    directory = opendir(pathFinale);
    if (directory == NULL){
        perror("Errore di apertura della directory");
        close(creaSocket);
        close(nuovaSocket);
        exit(EXIT_FAILURE);
    }
    struct stat nomeFile;
    char path[1024];
    /*lettura e invio dei nomi degli elementi presenti nella directory analizzata, controllando prima che siano file e non altro. 
    Ad ogni buffer inviato, funzione di controllo di ricezione del client, che invia un ack di conferma*/
    while ((strdirectory = readdir(directory))!=NULL){
        snprintf(path, sizeof(path), "%s/%s", pathFinale, strdirectory->d_name);
        if (stat(path, &nomeFile)==-1){
            perror("Errore nella fase di ottenimento delle informazioni del possibile file");
            closedir(directory);
            close(creaSocket);
            close(nuovaSocket);
            exit(EXIT_FAILURE);
        }
        if (S_ISREG(nomeFile.st_mode)){
            int byteInviati = send(nuovaSocket, strdirectory->d_name, strlen(strdirectory->d_name), 0);
            if (byteInviati < 0){
                perror("Errore nell'invio del file");
                closedir(directory);
                close(creaSocket);
                close(nuovaSocket);
                exit(EXIT_FAILURE);
            }
            ricezioneAck3(nuovaSocket, directory);
        }
    }
    //chiusura del processo
    closedir(directory);
    sem_post(semaphore);
    close(nuovaSocket);
    exit(EXIT_SUCCESS);
}


//funzione di inizializzazione del server
void Server( char* indirizzoIP, char* porta, char* rootDirectory){
    //controllo della presenza della rootDirectory e, se non esiste, la creo
    struct stat dir;
    char comando[1];
    if (stat(rootDirectory, &dir)==-1){
        if (mkdir(rootDirectory, 775)==-1){
            perror("Errore nella creazione della directory");
            exit(EXIT_FAILURE);
        }
    }
    else{
        if(!S_ISDIR(dir.st_mode)){
            perror("Il percorso in input esiste, ma non è una directory");
            exit(EXIT_FAILURE);
        }
    }
    //procedura di creazione della socket
    int creaSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (creaSocket==-1){
        perror("Errore nella creazione della socket");
        exit(EXIT_FAILURE);
    }
    //configurazione della struct che servirà nella fase di binding, con l'ndirizzo IP e numero di porta
    struct sockaddr_in indirizzoS, indirizzoC;
    indirizzoS.sin_family = AF_INET;
    indirizzoS.sin_addr.s_addr = inet_addr(indirizzoIP);
    indirizzoS.sin_port = htons(atoi(porta));
    //fase di binding tra socket e la coppia di elementi indirizzo IP/ porta
    if (bind(creaSocket, (struct sockaddr *)&indirizzoS, sizeof(indirizzoS))<0){
        perror("Errore nella fase di binding");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //metto in ascolto il server
    if (listen(creaSocket, 5)<0){
        perror("Errore, impossibile mettere in ascolto la socket creata");
        close(creaSocket);
        exit(EXIT_FAILURE);
    }
    //chiedo al server di accettare una eventuale richiesta di connessione pendente, e in caso di creare un processo parallelo che la gestisca
    while(1){
        socklen_t lunghezzaIndirizzo = sizeof(indirizzoC);
        int nuovaSocket = accept(creaSocket, (struct sockaddr *)&indirizzoC, &lunghezzaIndirizzo);
        if (nuovaSocket<0){
            perror("Errore, impossibile accettare la connessione");
            close(creaSocket);
            close(nuovaSocket);
            exit(EXIT_FAILURE);
        }
        //qui avviene lo sdoppiamento di processi
        pid_t pid = fork();
        //caso in cui l'operazione di fork fallisce
        if (pid<0){
            perror("Errore, impossibile gestire la richiesta della connessione");
            close(nuovaSocket);
            continue;
        }
        /*caso in cui il processo che sta eseguendo è il processo figlio. Esso si occuperà di gestire la richiesta client, ricevendo il comando e indirizzando
        il server verso la funzione che si occuperà della risposta*/
        else if (pid==0){
            close(creaSocket);
            int byteLetti = recv(nuovaSocket, comando, 1, 0);
            if (byteLetti!=1){
                perror("Errore nella ricezione del comando richiesto dal client");
                close(nuovaSocket);
                exit(EXIT_FAILURE);
            }
            if (send(nuovaSocket,"ack", strlen("ack"),0)<0){
                perror("Errore nell'invio dell'ack");
                close(nuovaSocket);
                exit(EXIT_FAILURE);
            }
            if (strcmp(comando,"1")==0){ricezioneFile(nuovaSocket, creaSocket, rootDirectory);}
            else if (strcmp(comando,"2")==0){invioFile(nuovaSocket, creaSocket, rootDirectory);}
            else if(strcmp(comando,"3")==0){listaFile(nuovaSocket, creaSocket, rootDirectory);}
            else{
                perror("Errore, impossibile accettare la richiesta del client");
                close(nuovaSocket);
                exit(EXIT_FAILURE);
            }
        }
        //caso in cui il processo che sta eseguendo è il processo padre, che continuerà a scansionare la socket in caso di eventuali connessioni
        else{
            close(nuovaSocket);
        }
    }
    close(creaSocket);
    return;
}


//main che reindirizza alla funzione server con gli input raccolti 
int main(int argc, char* argv[]){
    if (argc==7 && strcmp(argv[1],"-a")==0 && strcmp(argv[3],"-p")==0 && strcmp(argv[5],"-d")==0){Server(argv[2], argv[4], argv[6]);}
    else{
        perror("Errore di scrittura, riprovare.\n");
        exit(EXIT_FAILURE);
    }
    return 1;
}