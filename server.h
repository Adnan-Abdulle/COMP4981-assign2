//
// Created by Adnan Abdulle on 2026-03-05.
//

#ifndef COMP_4981_ASSIGN2_SERVER_H
#define COMP_4981_ASSIGN2_SERVER_H
#include <stdio.h>
#include "socket_funcs.h"
#include "string.h"

#define MAX_SIZE 1024
#define MAX_ARG 32

void start_server(void);
void child_pool(int fd);
void parse_commands(int client);
char* read_command(int client, char* buffer, size_t size);
int execute_builtin(char* command, int client);
int execute_command(char* command, int client);

#endif //COMP_4981_ASSIGN2_SERVER_H
