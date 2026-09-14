# C TCP Client-Server

A TCP client-server application built in C using socket programming. The project demonstrates communication between a client and server over a TCP connection.

## Features

- TCP client-server communication
- Socket creation and connection handling
- Client and server implemented separately
- Sends and receives data over the network
- Reusable socket functions
- Error handling for network operations

## Technologies

- C
- TCP/IP
- POSIX Sockets
- Socket Programming
- GCC

## How It Works

The server creates a TCP socket and waits for incoming connections. The client connects to the server through a specified address and port, allowing data to be exchanged between the two programs.

## How to Run

### 1. Clone the repository

```bash
git clone https://github.com/Adnan-Abdulle/C-TCP-Client-Server.git
cd C-TCP-Client-Server
```

### 2. Compile

Compile the server:

```bash
gcc server.c socket.c -o server
```

Compile the client:

```bash
gcc client.c socket.c -o client
```

### 3. Start the Server

Open a terminal and run:

```bash
./server
```

### 4. Start the Client

Open another terminal and run:

```bash
./client
```

The client will connect to the running server and communicate over TCP.

## What I Learned

This project helped me gain hands-on experience with TCP/IP, socket programming, client-server architecture, network communication, and handling connections in C.

## Author

Adnan Abdulle
