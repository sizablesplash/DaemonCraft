gcc $(find . -name "*.c") -o daemoncraft-pkg/usr/sbin/daemoncraft -lcurl -lssl -lcrypto
chmod +x daemoncraft-pkg/usr/sbin/daemoncraft
dpkg-deb --build daemoncraft-pkg daemoncraft_0.1.0_amd64.deb
