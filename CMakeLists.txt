cmake_minimum_required(VERSION 4.0)
project(COMP_4981_assign2 C)

set(CMAKE_C_STANDARD 11)

add_executable(COMP_4981_assign2 main.c
        socket_funcs.c
        server.c
        server.h
        client.c
        client.h)
