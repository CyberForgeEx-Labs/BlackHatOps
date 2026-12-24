# Basic Concepts

Standalone C examples that demonstrate core offensive-security primitives.
Each example is self-contained and lives in its own directory with its own
README.

> **Disclaimer**: These programs are for educational and authorized security
> testing only. Run them only on systems you own or have explicit written
> permission to test. Unauthorized use is illegal and unethical.

## Contents

| Directory | File(s) | Platform | Concept |
|-----------|---------|----------|---------|
| `socket-basics/` | `socket_server.c`, `socket_client.c` | Linux server / Windows client | TCP socket client-server exchange |
| `reverse-shell/` | `reverse_shell.c` | Windows | `cmd.exe` attached to an outbound TCP connection |
| `shellcode-execution/` | `shellcode.c` | Windows | `VirtualAlloc` + RX flip + thread execution |
| `process-injection/` | `rpi.c` | Windows | Remote process injection by PID |

## Prerequisites

- **Linux server**: `gcc` (e.g. `sudo apt install build-essential`).
- **Windows examples**: MinGW-w64 (`x86_64-w64-mingw32-gcc` or MSYS2 `gcc`).
- **Listener for the reverse shell**: Netcat (`nc`) or similar.

## Build

From the repository root:

```bash
make linux                # builds the Linux server into build/socket_server
make windows              # builds all Windows examples into build/
make windows WINCC=gcc    # MSYS2/MinGW on Windows
```

Or compile each example directly; exact commands are in the per-directory
READMEs.

## Common notes

- These binaries are routinely flagged by antivirus/EDR. Use an isolated
  virtual machine that you can snapshot and restore.
- The shellcode byte arrays are illustrative msfvenom output for x64
  Windows. Do not run third-party shellcode you did not generate yourself.
- The examples contain hardcoded default addresses/ports for convenience;
  override them with command-line arguments where supported, or edit the
  source.
- None of the examples implement authentication or encryption.
