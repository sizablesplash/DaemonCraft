# unused right now as I don't understand make

CC = gcc
CFLAGS = -Wall -Wextra -g -O0 \
  -I$(find . -name "*.h")

SRCS = $(find . -name "*.c")

OBJS = $((patsubst ./%.c, objs/%.o, $(SRCS))
TARGET = objs/daemoncraft

all: $(TARGET)

$(TARGET): $(OBJS)
    $(CC) $(OBJS) -o $(TARGET) -lssl -lcrypto -lcurl

objs/%.o: ./%.c
    @mkdir -p $(dir $@)
    $(CC) $(CFLAGS) -c $< -o $@