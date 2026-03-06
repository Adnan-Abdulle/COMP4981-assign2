//
// Created by Adnan Abdulle on 2026-02-05.
//

#include <syslog.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#include "socket_funcs.h"


int make_socket(void){

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    return server_fd;
}

void bind_socket(int fd){

    struct sockaddr_in addr;
    int addr_len = sizeof(addr);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(fd, (struct sockaddr *)&addr, (socklen_t)addr_len) == -1){
        perror("bind");
        close(fd);
        exit(EXIT_FAILURE);
    }
}

void listen_socket(int fd){

    if (listen(fd, SOMAXCONN) == -1) {
        perror("listen");
        close(fd);
        exit(EXIT_FAILURE);
    }
}


int accept_socket(int fd){
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    int client = accept(fd, (struct sockaddr *)&client_addr, &client_len);

    if (client == -1){
        perror("accept");
        return -1;
    }
    return client;
}

int connect_socket(const char* ip, uint16_t port){
    int fd;
    struct sockaddr_in addr;

    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0){
        perror("socket");
        return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &addr.sin_addr) <= 0){
        perror("inet_pton");
        close(fd);
        return -1;
    }

    if (connect(fd, (struct sockaddr*)&addr, sizeof(addr)) < 0){
        perror("connect");
        close(fd);
        return -1;
    }

    return fd;
}