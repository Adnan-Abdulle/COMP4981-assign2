//
// Created by Adnan Abdulle on 2026-03-05.
//

#include <stdlib.h>
#include "client.h"

int main(int argc, char* argv[]) {
    if (argc != 3){
        fprintf(stderr, "Improper command line arguments");
        return EXIT_FAILURE;
    }

    const char *ip = argv[1];
    uint16_t port = (uint16_t) atoi(argv[2]);
    int fd = connect_socket(ip, port);
    if (fd == -1) {
        perror("connect failed");
        return EXIT_FAILURE;
    }

    fd_set fds;
    char buffer[MAX_SIZE];

    while (1) {

        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        FD_SET(fd, &fds);

        int maxfd = (fd > STDIN_FILENO ? fd : STDIN_FILENO) + 1;

        int ready = select(maxfd, &fds, NULL, NULL, NULL);
        if (ready < 0) {
            perror("select");
            break;
        }

        if (FD_ISSET(STDIN_FILENO, &fds)) {
            ssize_t n = read(STDIN_FILENO, buffer, MAX_SIZE);
            if (n <= 0) break;
            write(fd, buffer, n);
        }

        if (FD_ISSET(fd, &fds)) {
            ssize_t n = read(fd, buffer, MAX_SIZE);
            if (n <= 0) break;
            write(STDOUT_FILENO, buffer, n);
        }
    }

}