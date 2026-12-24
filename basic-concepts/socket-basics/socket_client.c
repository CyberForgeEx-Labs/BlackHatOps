/*
 * Basic Socket Program - Windows TCP client (educational).
 *
 * Build:  gcc -Wall -Wextra -o client socket_client.c -lws2_32
 * Usage:  ./client.exe [host] [port]   (defaults: 127.0.0.1 4445)
 */
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int send_all(SOCKET s, const char *buf, int len)
{
    int sent = 0;

    while (sent < len) {
        int n = send(s, buf + sent, len - sent, 0);
        if (n <= 0) {
            return 0;
        }
        sent += n;
    }
    return 1;
}

int main(int argc, char **argv)
{
    SOCKET client_soc = INVALID_SOCKET;
    WSADATA wsa;
    struct sockaddr_in server_addr;
    const char *host = "127.0.0.1";
    unsigned short port = 4445;
    char message[] = "Hello I'm the client";
    char receive_buf[500];

    if (argc > 3) {
        fprintf(stderr, "usage: %s [host] [port]\n", argv[0]);
        return 1;
    }
    if (argc >= 2 && argv[1][0] != '\0') {
        host = argv[1];
    }
    if (argc >= 3) {
        char *end = NULL;
        unsigned long parsed = strtoul(argv[2], &end, 10);
        if (end == argv[2] || *end != '\0' || parsed == 0 || parsed > 65535) {
            fprintf(stderr, "invalid port: %s\n", argv[2]);
            return 1;
        }
        port = (unsigned short)parsed;
    }

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("[!] Winsock initialisation failed\n");
        return 1;
    }

    client_soc = socket(AF_INET, SOCK_STREAM, 0);
    if (client_soc == INVALID_SOCKET) {
        printf("[!] socket() failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) != 1) {
        printf("[!] Invalid host address: %s\n", host);
        closesocket(client_soc);
        WSACleanup();
        return 1;
    }

    if (connect(client_soc, (SOCKADDR *)&server_addr, sizeof(server_addr)) != 0) {
        printf("[!] connect() failed: %d\n", WSAGetLastError());
        closesocket(client_soc);
        WSACleanup();
        return 1;
    }

    memset(receive_buf, 0, sizeof(receive_buf));
    {
        int n = recv(client_soc, receive_buf, (int)sizeof(receive_buf) - 1, 0);
        if (n > 0) {
            receive_buf[n] = '\0';
            printf("Data From The Server : %s\n", receive_buf);
        } else {
            printf("[!] recv() failed: %d\n", WSAGetLastError());
        }
    }

    if (!send_all(client_soc, message, (int)(sizeof(message) - 1))) {
        printf("[!] send() failed: %d\n", WSAGetLastError());
    }

    closesocket(client_soc);
    WSACleanup();
    return 0;
}
