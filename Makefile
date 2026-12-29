CC         ?= gcc
CFLAGS     ?= -O2 -Wall -Wextra -Wno-unused-parameter -Wpointer-arith -pipe -g
CPPFLAGS   ?= -MMD -MP

LIBZIP_DIR := vendor/libzip-1.11.4

OBJS_DIR   := objs
BIN_OUT    := $(OBJS_DIR)/daemoncraft
SYS_BIN    := /usr/sbin/daemoncraft

INCS := \
	-Isrc \
	-I$(LIBZIP_DIR)/lib \
	-I$(LIBZIP_DIR)/build

DC_SRCS := $(shell find src -name '*.c' -print | sort)
DC_OBJS := $(patsubst %.c,$(OBJS_DIR)/%.o,$(DC_SRCS))
DC_DEPS := $(DC_OBJS:.o=.d)

# Adjust if your embedded web handler (e.g. SpyderFly/Mongoose) uses different TLS/crypto libs
LIBS := \
	$(LIBZIP_DIR)/build/lib/libzip.a \
	-lssl -lcrypto -lcurl -lcrypt -lz \
	-Wl,-E

.PHONY: all test release install clean distclean

all: $(BIN_OUT)

$(OBJS_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(INCS) -c $< -o $@

$(BIN_OUT): $(DC_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(DC_OBJS) $(LIBS) -o $@

test: $(DC_OBJS)
	rm -f $(SYS_BIN)
	$(CC) $(DC_OBJS) $(LIBS) -o $(SYS_BIN)
	chmod 755 $(SYS_BIN)

release: CFLAGS := -O3 -DNDEBUG -Wall -Wextra -Wno-unused-parameter -Wpointer-arith -pipe
release: clean all

install: $(BIN_OUT)
	rm -f $(SYS_BIN)
	cp $(BIN_OUT) $(SYS_BIN)
	chmod 755 $(SYS_BIN)

clean:
	rm -rf $(OBJS_DIR)

distclean: clean

-include $(DC_DEPS)