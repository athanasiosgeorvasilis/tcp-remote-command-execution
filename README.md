# Remote Command Execution – Client/Server using TCP Sockets

**University of Alicante**
Department of Computer Science & Engineering
Course: Operating Systems (Erasmus 2024–2025)
Author: Athanasios Georvasilis

---

## Description

This project implements a **client-server application** in C for remote command execution using **TCP sockets**.
The client connects to the server, sends system commands, and receives the output produced by the server.
The server also maintains a **history of executed commands**, which it prints upon receiving the `exit` command.

This exercise demonstrates process communication over a network, command execution using process pipes,
and dynamic memory handling for maintaining command history.

---

## Compilation and Execution

### Compile

```bash
gcc -o server server_extend_y_history.c
gcc -o client client_extend_y_history.c
```

### Run the Server

```bash
./server 9999
```

### Run the Client (in a separate terminal)

```bash
./client localhost 9999
```

---

## Program Overview

### Server

* Creates a socket, binds it to a port, and waits for client connections.
* Receives commands from the client through the socket.
* Executes each command using `popen()` and sends the output back.
* Stores every executed command in a **history buffer**.
* When receiving `exit`, prints all stored commands and terminates.

### Client

* Connects to the server using hostname and port as arguments.
* Reads user input and sends it to the server.
* Displays the output received from the server.
* Sends `exit` to end the connection gracefully.

---

## Example Usage

**Server Terminal:**

```
$ ./server 9999
Command received: ls
Command received: date
Command received: whoami
Server exiting...
Command Execution History:
1: ls
2: date
3: whoami
```

**Client Terminal:**

```
$ ./client localhost 9999
Please enter the command (or type 'exit' to quit): ls
Server response: file1.txt file2.c server client
Please enter the command (or type 'exit' to quit): date
Server response: Tue Nov 12 18:42:51 2024
Please enter the command (or type 'exit' to quit): exit
Client exiting...
```

---

## Related Files

* `client_extend_y_history.c` – Final client version supporting multiple commands
* `server_extend_y_history.c` – Final server version with command history
* `client_extend.c`, `server_extend.c` – Intermediate versions
* `client.c`, `server.c` – Basic test implementations
* `report.pdf` – Detailed report with implementation and analysis

---

## Key Concepts

* TCP socket communication (`socket()`, `bind()`, `listen()`, `accept()`, `connect()`)
* Command execution with `popen()` and process pipes
* Dynamic memory allocation for command history
* Safe communication termination using the `exit` command
* Error handling and resource management in network programming

---
