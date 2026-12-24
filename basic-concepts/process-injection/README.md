# Remote Process Injection - Shellcode

`rpi.c` demonstrates classic remote-thread injection on Windows:
`OpenProcess` → `VirtualAllocEx` → `WriteProcessMemory` →
`VirtualProtectEx` → `CreateRemoteThread`.

> Educational use only. Run only against a process you own in an isolated VM
> you control.

## How it works

1. The example x64 msfvenom reverse-shell payload is held in a read-only
   array. It connects back to `192.168.1.52:8888`; regenerate it for your
   own lab if you need a different endpoint.
2. `OpenProcess` requests only the rights needed for the technique
   (`PROCESS_CREATE_THREAD`, `PROCESS_QUERY_INFORMATION`,
   `PROCESS_VM_OPERATION`, `PROCESS_VM_WRITE`, `PROCESS_VM_READ`).
3. `VirtualAllocEx` allocates `PAGE_READWRITE` memory in the target.
4. `WriteProcessMemory` copies the payload; the number of bytes written is
   checked.
5. `VirtualProtectEx` changes the memory to `PAGE_EXECUTE_READ` before
   execution.
6. `CreateRemoteThread` starts a thread at the payload address.
7. Cleanup closes the thread/process handles and releases the remote
   allocation with `VirtualFreeEx`.

## Build

```bash
# MinGW-w64 cross-compile
x86_64-w64-mingw32-gcc -Wall -Wextra -O2 -std=c11 -o inject.exe rpi.c
```

On Windows with MSYS2/MinGW use `gcc` instead of `x86_64-w64-mingw32-gcc`.

## Usage

```powershell
inject.exe <PID>
```

Find a target PID with `tasklist` (for example, a disposable
`notepad.exe` you started yourself).

## Requirements and limitations

- The injector and target process must have the same architecture (x64).
- The target process must be accessible with the requested rights; some
  protected processes will reject even an elevated injector.
- The payload itself is not sandboxed: it executes with the target
  process's privileges.
- Windows Defender/EDR may detect or block the technique.

## Troubleshooting

- **`OpenProcess failed`**: the PID may not exist, belong to another user,
  or be protected. Run as Administrator for your own lab processes.
- **`VirtualAllocEx`/`WriteProcessMemory` failed**: check access rights and
  whether security software blocked the calls.
- **`CreateRemoteThread failed`**: confirm the target architecture and that
  the payload address is executable.
