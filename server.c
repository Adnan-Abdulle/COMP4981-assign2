//
// Created by Adnan Abdulle on 2026-03-05.
//
#include <sys/fcntl.h>
#include "server.h"

void start_server(void){
    int fd = make_socket();
    bind_socket(fd);
    listen_socket(fd);
    printf("Server successfully created!!\n");
    child_pool(fd);
}


char* read_command(int client, char* buffer, size_t size){
    ssize_t bytes = read(client, buffer, size - 1);
    if (bytes <= 0) {
        return NULL;
    }

    buffer[bytes] = '\0';
    buffer[strcspn(buffer, "\r\n")] = '\0';

    char* command = strtok(buffer, " ");
    return command;
}

int execute_builtin(char* command, int client) {
    if (command == NULL){
        return 1;
    }

    if (strcmp(command, "exit") == 0){
        return -1;
    }

    if (strcmp(command, "cd") == 0) {
        char *path = strtok(NULL, " ");
        if (path != NULL) {
            if (chdir(path) != 0) {
                char buffer[MAX_SIZE];

                snprintf(buffer, MAX_SIZE, "cd: no such file or directory: %s\n", path);
                write(client, buffer, strlen(buffer));
            }
        }
        return 1;
    }
    return 0;
}

int execute_command(char* command, int client){
    pid_t pid = fork();

    if (pid < 0){
        perror("fork");
        return - 1;
    }
    if (pid == 0){
        char* argv[MAX_ARG];
        int i = 0;

        char *inputFile = NULL;
        char *outputFile = NULL;
        char *errorFile = NULL;

        while (command != NULL){
            if (strcmp(command, "<") == 0){
                command = strtok(NULL, " ");
                inputFile = command;

            }else if (strcmp(command, ">") == 0){
                command = strtok(NULL, " ");
                outputFile = command;

            } else if (strcmp(command, "2>") == 0){
                command = strtok(NULL, " ");
                errorFile = command;

            } else {
                argv[i] = command;
                i++;
            }
            command = strtok(NULL, " ");
        }
        argv[i] = NULL;

        if (inputFile != NULL){
            int fd = open(inputFile, O_RDONLY);
            if (fd < 0 ){
                perror("open");
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        if (outputFile != NULL){
            int fd = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0 ){
                perror("open");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        } else {
            dup2(client, STDOUT_FILENO);
        }
        if (errorFile != NULL){
            int fd  = open(errorFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0 ){
                perror("open");
                exit(1);
            }
            dup2(fd, STDERR_FILENO);
            close(fd);
        } else {
            dup2(client, STDERR_FILENO);

        }
        close(client);
        if (argv[0] == NULL) {
            exit(0);
        }
        if (execvp(argv[0], argv) == -1){
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, NULL, 0);
    }
    return 0;
}

void parse_commands(int client){
    while (1) {

        char buffer[MAX_SIZE];
        char cwd[1024];

        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            write(client, cwd, strlen(cwd));
            write(client, " % ", 3);
        }

        char* command = read_command(client, buffer, MAX_SIZE);
        if (command == NULL){
            break;
        }

        int builtin = execute_builtin(command, client);
        if (builtin == -1){
            break;
        }
        if (builtin == 1){
            continue;
        }
        else {
            if (execute_command(command, client) == -1) {
                break;
            }
        }
    }
}

void child_pool(int fd){

    for (int i = 0; i < 5; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            return;
        }
        if (pid == 0){
            while (1){
                int client = accept_socket(fd);
                if (client < 0){
                    perror("accept\n");
                }
                printf("PID %d handling client fd %d\n", getpid(), client);
                parse_commands(client);
                close(client);
            }
            exit(0);
        }
    }
    while (1) {
        pause();
    }
    close(fd);
}
