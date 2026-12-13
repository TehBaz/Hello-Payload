#   Build with ps5-payload-sdk:
#     export PS5_PAYLOAD_SDK=/opt/ps5-payload-sdk
#     make
#   Send to the console (elfldr listens on 9021):
#     export PS5_HOST=192.168.x.x
#     make test

ifndef PS5_PAYLOAD_SDK
  $(error PS5_PAYLOAD_SDK is undefined)
endif

include $(PS5_PAYLOAD_SDK)/toolchain/prospero.mk

ELF := hello_notify.elf
CFLAGS := -Wall -Werror -O2

all: $(ELF)

$(ELF): main.c
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f $(ELF)

test: $(ELF)
	$(PS5_DEPLOY) -h $(PS5_HOST) -p $(PS5_PORT) $^
