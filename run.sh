rm /usr/sbin/daemoncraft > /dev/null
gcc -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer $(find . -name "*.c") -o /usr/sbin/daemoncraft -lssl -lcrypto
#gcc $(find . -name "*.c") -o /usr/sbin/daemoncraft -lssl -lcrypto
#sudo daemoncraft

while true; do
  echo ""
  echo "1) web server"
  echo "2) CLI manager"
  echo "3) Third action"
  read -r -p "Choose an option [1-3]: " choice

  case "$choice" in
    1)
      sudo daemoncraft -s web/daemoncraft
      break
      ;;
    2)
      sudo daemoncraft -m
      break
      ;;
    3)
      echo "Running option 3..."
      # Put command 3 here
      break
      ;;
    *)
      echo "Invalid choice '$choice'. Try 1, 2, 3, or q."
      ;;
  esac
done
