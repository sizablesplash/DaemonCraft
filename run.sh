rm /usr/sbin/daemoncraft > /dev/null

gcc -O2 -Wall \
  -Ivendor/libzip-1.11.4/lib \
  -Ivendor/libzip-1.11.4/build \
  $(find src -name "*.c") \
  vendor/libzip-1.11.4/build/lib/libzip.a \
  -lssl -lcrypto -lz -lcurl \
  -o /usr/sbin/daemoncraft

#gcc src/cli/*.c src/core/*.c src/web/spyderfly/*.c -o /usr/sbin/daemoncraft -lssl -lcrypto -lcurl -lzip
#gcc src/*.c src/cli/*.c src/core/*.c src/lib/*.c src/misc/*.c src/os/*.c src/web/*.c src/web/spyderfly/*.c -o /usr/sbin/daemoncraft -lssl -lcrypto
#gcc $(find . -name "*.c") -o /usr/sbin/daemoncraft -lssl -lcrypto
#sudo daemoncraft

#while true; do
#  echo ""
#  echo "1) web server"
#  echo "2) CLI manager"
#  echo "3) Third action"
#  read -r -p "Choose an option [1-3]: " choice

#  case "$choice" in
#    1)
#      sudo daemoncraft -s web/daemoncraft
#      break
#      ;;
#    2)
#      sudo daemoncraft -m
#      break
#      ;;
#    3)
#      echo "Running option 3..."
#      # Put command 3 here
#      break
#      ;;
#    *)
#      echo "Invalid choice '$choice'. Try 1, 2, 3, or q."
#      ;;
#  esac
#done
