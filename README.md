# MyFileTransferApp
**MyFileTransferApp** is an academic project implementing a client-server application for transferring files over a network. 
The application consists of two programs:

- **Server**: Handles client requests for reading, writing, or listing files. Supports parallel processing using `fork()` for concurrent client connections.
- **Client**: Sends requests to the server to upload files, download files, or list files in a server directory.

The system is designed to demonstrate socket programming, process management, and synchronization with semaphores in C.

## Server Details

The server performs the following operations:

1. **Root Directory Management**  
   - Checks if the root directory exists; creates it if necessary using `sys/stat.h`.  
   - Validates that the path is a directory.

2. **Socket Setup**  
   - Creates a TCP socket (`AF_INET`, `SOCK_STREAM`).  
   - Binds it to a specified IP address and port.  
   - Listens for incoming connections with a maximum queue of 5.

3. **Concurrency**  
   - Uses `fork()` to handle each incoming client connection in a child process.  
   - Supports multiple simultaneous client requests.

4. **Request Handling**  
   - Receives a command value (`1`, `2`, or `3`) from the client indicating the type of operation:
     - **1:** Receive file from client (`ricezioneFile`)  
     - **2:** Send file to client (`invioFile`)  
     - **3:** List files in a server directory (`listaFile`)  

5. **Synchronization and Reliability**  
   - Uses semaphores (`semaphore.h`) to ensure exclusive access to shared resources.  
   - Implements acknowledgment (`ack`) messages for reliable data transfer.  
   - Errors are reported using `perror()` and lead to safe termination of the child process.

## Client Details

The client program executes one of three operations based on user input:

1. **Client1: Upload a File**  
   - Opens the file in read mode.  
   - Sends the destination path to the server.  
   - Sends the file contents to the server while receiving `ack` for each block.

2. **Client2: Download a File**  
   - Sends the path of the file to download to the server.  
   - Creates a local file and writes incoming data from the server.  
   - Confirms receipt of each block via `ack`.

3. **Client3: List Files in a Directory**  
   - Sends the path of the server directory to the server.  
   - Receives the names of all files in the directory.  
   - Displays them on the screen.

All client operations use TCP sockets (`send` and `recv`) and validate successful operations using `ack` messages. Errors trigger `perror()` and terminate the client safely.

## Requirements
* C compiler (gcc or clang)
* POSIX-compliant system (Linux/macOS)
* Standard C libraries: sys/socket.h, arpa/inet.h, sys/stat.h, dirent.h, semaphore.h

## Compilation

Both client and server can be compiled with `gcc`. Example commands:

```bash
gcc myFTserver.c -o myFTserver -lpthread
gcc myFTclient.c -o myFTclient
```
> Make sure to link -lpthread if your semaphore implementation requires it.

## Usage

### Server
```bash
./myFTserver -a <IP_ADDRESS> -p <PORT> -d <ROOT_DIRECTORY>
```
* IP_ADDRESS: Server IP (e.g., 127.0.0.1)
* PORT: TCP port number (e.g., 8080)
* ROOT_DIRECTORY: Directory where files will be stored
### Client
```bash
./myFTclient -a <SERVER_IP> -p <SERVER_PORT> -c <COMMAND> -f <FILE_PATH_OR_DIRECTORY>
```
* COMMAND: 1 (upload), 2 (download), 3 (list files)
* FILE_PATH_OR_DIRECTORY: Path of the file or directory for the operation
