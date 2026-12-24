# Basic Socket Program

A minimal TCP client/server pair demonstrating Winsock (Windows client) and
POSIX sockets (Linux server).

> Educational use only. Test only on systems you own or have permission to
> test.

## Files

- `socket_server.c` — Linux/POSIX TCP server. Sends a greeting and prints one
  message received from the client.
- `socket_client.c` — Windows Winsock TCP client. Receives the greeting and
  sends a message.

## Build

```bash
# Linux server — via the repo root Makefile:
make linux        # produces build/socket_server

# or compile directly
# Linux server
gcc -Wall -Wextra -O2 -std=c11 -o server socket_server.c

# Windows client (MinGW-w64)
x86_64-w64-mingw32-gcc -Wall -Wextra -O2 -std=c11 -o client.exe socket_client.c -lws2_32
```

On Windows with MSYS2/MinGW use `gcc` instead of `x86_64-w64-mingw32-gcc`.

## Usage

```bash
# Linux
./server [port]                 # default: 4445, binds to 0.0.0.0

# Windows
client.exe [host] [port]        # default: 127.0.0.1 4445
```

Example (two VMs or a VM plus host on the same isolated network):

```bash
./server 4445
client.exe 192.0.2.10 4445
```

The server binds `INADDR_ANY`. To restrict it to a single interface, change
`server_addr.sin_addr` in `socket_server.c` to a specific address using
`inet_pton(AF_INET, "192.0.2.10", &server_addr.sin_addr)`.

## Expected output

Server:

```
Server listening on port 4445
Client Connected With Server.
Client Sent : Hello I'm the client
```

Client:

```
Data From The Server : Hello I'm Server Talking!!
```

## Implementation notes

- The server validates `port` and checks the return values of `socket`,
  `setsockopt`, `bind`, `listen`, `accept`, `send`, and `recv`. It ignores
  `SIGPIPE` and retries interrupted sends, so a client that disconnects early
  is reported as a send error instead of killing the process.
- The client validates `host`/`port`, checks `socket`, `connect`, `recv`,
  and `send`, and null-terminates the receive buffer before printing.
- Neither side handles multiple concurrent clients; these are single-shot
  teaching examples.

## Troubleshooting

- **Connection refused**: start the server first and check firewall rules.
- **`gcc` not found on Windows**: install MSYS2/MinGW-w64 and add it to PATH.
- **Bind failed**: the port may already be in use; try another port.
