# BlackHatOps - Offensive Security Operations

A collection of C programs for **educational and authorized-security-testing
purposes only**. The repository demonstrates socket programming, a reverse
shell, in-memory shellcode execution, remote process injection, and a
Windows controller/agent pair.

> **Disclaimer**: Use these programs only on systems you own or have explicit
> written permission to test. Unauthorized use is illegal and unethical. The
> authors are not responsible for misuse or damage. Always comply with local
> laws and regulations.

## What each program does

### Basic Concepts (`basic-concepts/`)

| Program | Platform | What it teaches |
| :--- | :--- | :--- |
| `socket-basics/` | client: Windows, server: Linux | A minimal TCP client/server pair. The server binds `0.0.0.0:4445`, sends a greeting, receives one message, and exits; the client connects, prints the greeting, sends its own message, and exits. Teaches `socket`/`bind`/`listen`/`accept`/`connect`/`send`/`recv`, `SO_REUSEADDR`, and `inet_pton`. |
| `reverse-shell/` | Windows | Connects **out** to a listener and attaches `cmd.exe` standard input/output/error to the socket via `CreateProcess` with `STARTF_USESTDHANDLES`. The `cmd.exe` is hidden and runs with the launcher's privileges. Teaches outbound connections and handle inheritance. |
| `shellcode-execution/` | Windows | Stores an example x64 shellcode (launches `notepad.exe`), allocates memory with `VirtualAlloc` as `PAGE_READWRITE`, copies the bytes, flips the region to `PAGE_EXECUTE_READ` with `VirtualProtect`, then runs it with `CreateThread`. Teaches RW→RX discipline and thread-based code execution. |
| `process-injection/` | Windows | Takes a target PID, opens it with `OpenProcess` (least privilege), allocates `PAGE_READWRITE` memory with `VirtualAllocEx`, writes an example reverse-shell payload with `WriteProcessMemory`, flips it to `PAGE_EXECUTE_READ` with `VirtualProtectEx`, then starts it with `CreateRemoteThread`. Teaches remote memory management and handle cleanup. |

### Main Project (`main-project/`)

| Program | Platform | What it does |
| :--- | :--- | :--- |
| `server.c` | Linux/POSIX | The controller. Binds a port (default `4444`), accepts an agent connection, and sends commands over a length-prefixed wire format. Reads frames until a response arrives, XOR-decodes output, and prints keylog frames as they arrive. Teaches a request/response controller with framing. |
| `backdoor.c` | Windows | The agent. Connects back to the controller (`host`/`port` overridable), then loops receiving framed commands: `q`, `cd`, `persist`, `keylog`, `inject`, `exploit`, `stealth`, and arbitrary commands run through `_popen`. Also demonstrates ETW/AMSI patching, a keylogger thread, persistence helpers, and an in-memory payload loader. |
| `protocol.h` | both | Shared frame format (`[type:1][length:4 LE][payload]`), XOR keys, size limits, and little-endian helpers used by both `server.c` and `backdoor.c`. |

Each program's directory also contains its own `README.md` with build and
usage details.

## Layout

```
.
├── Makefile
├── README.md
├── basic-concepts/
│   ├── README.md
│   ├── socket-basics/          TCP client (Windows) + server (Linux)
│   ├── reverse-shell/          cmd.exe over TCP (Windows)
│   ├── shellcode-execution/    VirtualAlloc + thread (Windows)
│   └── process-injection/      Remote thread injection by PID (Windows)
└── main-project/
    ├── README.md
    ├── protocol.h              Shared frame format and XOR keys
    ├── server.c                POSIX controller (Linux)
    └── backdoor.c              Windows agent
```

## Prerequisites

- **Linux / POSIX**: `gcc` and `make` (e.g. `sudo apt install build-essential`).
- **Windows targets**: MinGW-w64 (`x86_64-w64-mingw32-gcc` or MSYS2 `gcc`).
- **Optional**: Netcat for the reverse-shell example.

## Build

From the repository root:

```bash
make linux      # builds build/server and build/socket_server with the native compiler
make windows    # cross-compiles the Windows binaries into build/
make all        # both
make clean
```

On Windows with MSYS2/MinGW, build the Windows targets with:

```bash
make windows WINCC=gcc
```

The Makefile uses `-Wall -Wextra -O2 -std=c11`. All Windows networking targets
link `-lws2_32`.

Individual programs can also be compiled directly; see each directory's
README for the exact command.

## Security notes

- The controller/agent wire format uses a fixed-key XOR, which is
  **obfuscation, not encryption**. There is no authentication, integrity
  protection, or replay protection.
- The reverse shell and agent execute commands with the privileges of the
  account that starts them (Windows `cmd.exe` and `_popen`, respectively).
- Shellcode byte arrays in the examples are illustrative msfvenom output.
  Do not run third-party shellcode you did not generate yourself.
- Persistence, defense-evasion, and event-log-clearing routines modify the
  host. Test only in isolated virtual machines that you can snapshot and
  restore.

## License

Distributed under the [MIT License](LICENSE).

## Status

The "Basic Concepts" examples compile cleanly with MinGW-w64. `main-project`
builds on Windows with MinGW-w64. Both Linux/POSIX programs (`build/server`
and `build/socket_server`) compile warning-free with `-Wall -Wextra -O2
-std=c11` and were built and exercised end-to-end on a Linux host: the socket
server exchanged a greeting and message with a TCP client, and the controller
drove a mock agent through the framed protocol (commands, responses, and
keylog frames). Both POSIX programs ignore `SIGPIPE` (and retry `EINTR`), so
a peer that disconnects early no longer terminates the server.
