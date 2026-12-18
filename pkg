#gcc -O2 -Wall \
#  -Ivendor/libzip-1.11.4/lib \
#  -Ivendor/libzip-1.11.4/build \
#  $(find src -name "*.c") \
#  vendor/libzip-1.11.4/build/lib/libzip.a \
#  -lssl -lcrypto -lz -lcurl \
#  -o daemoncraft-pkg/usr/sbin/daemoncraft

rm /usr/sbin/daemoncraft
make test
cp /usr/sbin/daemoncraft daemoncraft-pkg/usr/sbin/daemoncraft

#gcc src/cli/*.c src/core/*.c src/web/spyderfly/*.c -o /usr/sbin/daemoncraft -lssl -lcrypto -lcurl -lzip
#gcc $(find . -name "*.c") -o daemoncraft-pkg/usr/sbin/daemoncraft -lcurl -lssl -lcrypto
chmod +x daemoncraft-pkg/usr/sbin/daemoncraft

echo "I don't trust myself, so just copy this and adjust the version"
echo ""
echo "HEY DUMMY! DID YOU CHANGE THE LOCATIONS IN THE MAIN HEADER?!?!?!?!?!"
echo ""

echo "dpkg-deb --build daemoncraft-pkg daemoncraft_0.1.3_amd64.deb"
echo "mv daemoncraft_0.1.3_amd64.deb /var/www/repos/daemoncraft/pool/main/"

echo "bash /var/www/repos/update-all.sh"
echo ""
