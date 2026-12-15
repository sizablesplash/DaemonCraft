rm /usr/sbin/daemoncraft > /dev/null

gcc -O2 -Wall \
  -Ivendor/libzip-1.11.4/lib \
  -Ivendor/libzip-1.11.4/build \
  src/cli/*.c \
  src/core/*.c \
  src/misc/*.c \
  src/web/spyderfly/*.c \
  vendor/libzip-1.11.4/build/lib/libzip.a \
  -lssl -lcrypto -lz -lcurl \
  -o /usr/sbin/daemoncraft


#gcc -O2 -Wall \
#  -Ivendor/libzip-1.11.4/lib \
#  -Ivendor/libzip-1.11.4/build \
#  $(find src -name "*.c") \
#  vendor/libzip-1.11.4/build/lib/libzip.a \
#  -lssl -lcrypto -lz -lcurl \
#  -o /usr/sbin/daemoncraft



#gcc src/cli/*.c src/core/*.c src/web/spyderfly/*.c -o /usr/sbin/daemoncraft -lssl -lcrypto -lcurl -lzip
#gcc src/*.c src/cli/*.c src/core/*.c src/lib/*.c src/misc/*.c src/os/*.c src/web/*.c src/web/spyderfly/*.c -o /usr/sbin/daemoncraft -lssl -lcrypto