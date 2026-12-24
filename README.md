# BlackHatOps - Offensive Security Operations

A collection of C programs for **educational and authorized-security-testing
purposes**. The repository demonstrates socket programming, a reverse shell,
in-memory shellcode execution, remote process injection, and a Windows
controller/agent pair.

> **Disclaimer**: Use these programs only on systems you own or have explicit
> written permission to test. Unauthorized use is illegal and unethical. The
> authors are not responsible for misuse or damage. Always comply with local
> laws and regulations.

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

Each subdirectory contains its own `README.md` with the details of that
program.

## Prerequisites

- **Linux / POSIX**: `gcc` and `make` (e.g. `sudo apt install build-essential`).
- **Windows targets**: MinGW-w64 (`x86_64-w64-mingw32-gcc` or MSYS2 `gcc`).
- **Optional**: Netcat for the reverse-shell example.

## Build

From the repository root:

```bash
make linux      # builds build/server with the native compiler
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

## Status

The "Basic Concepts" examples compile cleanly with MinGW-w64. `main-project`
builds on Windows with MinGW-w64; the POSIX controller is intended for Linux
and was syntax-checked during the last cleanup but not link-tested on a Linux
host.
