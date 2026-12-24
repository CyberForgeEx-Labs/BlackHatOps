/*
 * Basic Socket Program - Linux TCP server (educational).
 *
 * Build:  gcc -Wall -Wextra -o server socket_server.c
 * Usage:  ./server [port]          (default: 4445)
 *
 * Binds to all interfaces; change server_addr.sin_addr to a specific
 * address (e.g. inet_pton(AF_INET, "192.168.1.52", &server_addr.sin_addr))
 * if you want to restrict it.
 */
#define _POSIX_C_SOURCE 200809L

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

static int send_all(int fd, const char *buf, size_t len)
{
    size_t sent = 0;
    while (sent < len) {
        ssize_t n = send(fd, buf + sent, len - sent, 0);
        if (n < 0 && errno == EINTR) {
            continue;
        }
        if (n <= 0) {
            return 0;
        }
        sent += (size_t)n;
    }
    return 1;
}

int main(int argc, char **argv)
{
    int server_socket;
    int client_socket;
    struct sockaddr_in server_addr;
    char greeting[] = "Hello I'm Server Talking!!";
    char receive_buf[700];
    unsigned short port = 4445;
    int optval = 1;
    ssize_t n;

    /* A client that disconnects early must not kill the server via SIGPIPE. */
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    if (argc > 2) {
        fprintf(stderr, "usage: %s [port]\n", argv[0]);
        return 1;
    }
    if (argc == 2) {
        char *end = NULL;
        unsigned long parsed;
        errno = 0;
        parsed = strtoul(argv[1], &end, 10);
        if (errno != 0 || end == argv[1] || *end != '\0' || parsed == 0 || parsed > 65535) {
            fprintf(stderr, "invalid port: %s\n", argv[1]);
            return 1;
        }
        port = (unsigned short)parsed;
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return 1;
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        close(server_socket);
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 5) < 0) {
        perror("listen");
        close(server_socket);
        return 1;
    }

    printf("Server listening on port %u\n", (unsigned)port);
    fflush(stdout);

    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
        perror("accept");
        close(server_socket);
        return 1;
    }
    printf("Client Connected With Server.\n");

    if (!send_all(client_socket, greeting, sizeof(greeting) - 1)) {
        perror("send");
    }

    memset(receive_buf, 0, sizeof(receive_buf));
    n = recv(client_socket, receive_buf, sizeof(receive_buf) - 1, 0);
    if (n > 0) {
        receive_buf[n] = '\0';
        printf("Client Sent : %s\n", receive_buf);
    } else if (n < 0) {
        perror("recv");
    }

    close(client_socket);
    close(server_socket);
    return 0;
}
