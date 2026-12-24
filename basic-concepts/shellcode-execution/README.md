# Shellcode Execution Program

`shellcode.c` demonstrates in-memory execution of a position-independent
payload on Windows.

> Educational use only. Run only in an isolated VM you control. The payload
> is illustrative msfvenom output (x64, launches `notepad.exe`); do not run
> third-party shellcode you did not generate yourself.

## How it works

1. The sample shellcode is stored in a read-only `static const` array.
2. `VirtualAlloc` reserves and commits memory as `PAGE_READWRITE`.
3. `memcpy` copies the payload into the allocation.
4. `VirtualProtect` flips the region to `PAGE_EXECUTE_READ` (the old
   protection is saved and the page is never left RWX).
5. After a keypress, `CreateThread` starts execution at the payload address.
6. `WaitForSingleObject` waits, then the thread handle is closed and the
   allocation is released with `VirtualFree`.

## Build

```bash
# MinGW-w64 cross-compile
x86_64-w64-mingw32-gcc -Wall -Wextra -O2 -std=c11 -o shellcode.exe shellcode.c
```

On Windows with MSYS2/MinGW use `gcc` instead of `x86_64-w64-mingw32-gcc`.

## Usage

```powershell
shellcode.exe
```

Press Enter when prompted to execute the payload. The payload launches
`notepad.exe`, so expect a new Notepad window.

## Notes

- The payload is x64; compile a matching architecture and use a matching
  shellcode.
- The `VirtualAlloc`/`VirtualProtect`/`CreateThread` sequence is a classic
  detection signature. Antivirus/EDR may quarantine the binary.
- `VirtualProtect` uses `PAGE_EXECUTE_READ` with no write access; if you
  modify the payload after copying it, do so before flipping protection.
- The README of the previous revision claimed cleanup with `VirtualFree`; the
  current code actually does it.

## Troubleshooting

- **`VirtualAlloc failed`**: check available memory and process limits.
- **`VirtualProtect failed`**: the allocation may have been quarantined or
  the address range invalid.
- **Payload does not run**: verify the shellcode matches x64 and was copied
  completely.
