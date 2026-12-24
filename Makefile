# BlackHatOps build targets (educational / authorized testing only).
#
# `make linux` builds the POSIX controller and the Linux socket server.
# `make windows` cross-compiles the Windows agent and examples.
# Override WINCC to use a native MinGW gcc, e.g. `make windows WINCC=gcc`.

CC       ?= gcc
WINCC    ?= x86_64-w64-mingw32-gcc
CFLAGS   ?= -Wall -Wextra -O2 -std=c11
WINFLAGS ?= $(CFLAGS)
WINSOCK  ?= -lws2_32
BUILD    ?= build

LINUX_BIN   := $(BUILD)/server $(BUILD)/socket_server
WINDOWS_BIN := $(BUILD)/backdoor.exe \
               $(BUILD)/socket_client.exe \
               $(BUILD)/reverse_shell.exe \
               $(BUILD)/shellcode.exe \
               $(BUILD)/inject.exe

.PHONY: all linux windows clean

all: linux windows

linux: $(LINUX_BIN)

windows: $(WINDOWS_BIN)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/server: main-project/server.c main-project/protocol.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ main-project/server.c

$(BUILD)/socket_server: basic-concepts/socket-basics/socket_server.c | $(BUILD)
	$(CC) $(CFLAGS) -o $@ basic-concepts/socket-basics/socket_server.c

$(BUILD)/backdoor.exe: main-project/backdoor.c main-project/protocol.h | $(BUILD)
	$(WINCC) $(WINFLAGS) -o $@ main-project/backdoor.c $(WINSOCK)

$(BUILD)/socket_client.exe: basic-concepts/socket-basics/socket_client.c | $(BUILD)
	$(WINCC) $(WINFLAGS) -o $@ basic-concepts/socket-basics/socket_client.c $(WINSOCK)

$(BUILD)/reverse_shell.exe: basic-concepts/reverse-shell/reverse_shell.c | $(BUILD)
	$(WINCC) $(WINFLAGS) -o $@ basic-concepts/reverse-shell/reverse_shell.c $(WINSOCK)

$(BUILD)/shellcode.exe: basic-concepts/shellcode-execution/shellcode.c | $(BUILD)
	$(WINCC) $(WINFLAGS) -o $@ basic-concepts/shellcode-execution/shellcode.c

$(BUILD)/inject.exe: basic-concepts/process-injection/rpi.c | $(BUILD)
	$(WINCC) $(WINFLAGS) -o $@ basic-concepts/process-injection/rpi.c

clean:
	rm -rf $(BUILD)
