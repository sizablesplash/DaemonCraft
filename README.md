# DaemonCraft

DaemonCraft is a Minecraft server manager I started when I had issues with SpyderFly. At this rate, DaemonCraft will release first. Early release of DaemonCraft will probably not even have a built in web server unless I cut down either NGINX or some other web server or finally figure out SpyderFly, who knows.
If DaemonCraft launches with no web server, what does that mean? Well, essentially a LEMP stack for DaemonCraft, just a lot simpiler than something like Nextcloud. When I say "LEMP stack" that's just as a way to describe it. Early DaemonCraft releases will definitely not use SQL, but later releases have the chance.

# Install

There are two ways to install DaemonCraft. First, via apt:

```
sudo apt install curl gpg -y
curl -fsSL https://repo.sizablesplash.com/pubkey.gpg | sudo gpg --dearmor -o /etc/apt/trusted.gpg.d/sizablesplash.gpg
echo "deb [arch=amd64 signed-by=/etc/apt/trusted.gpg.d/sizablesplash.gpg] https://repo.sizablesplash.com/daemoncraft stable main" | sudo tee /etc/apt/sources.list.d/daemoncraft.list
sudo apt update
sudo apt install daemoncraft -y
```

Second: download the deb package. Either via GitHub or https://repo.sizablesplash.com/daemoncraft/ you can download it, and install.

# Compiling
DaemonCraft is written in C. You'll need to install build essentials, GCC, make, and a few others.
For libraries, DaemonCraft uses OpenSSL for decoding the server URL, libcurl for a currently unused part of the code, and libzip for the BDS.
Libzip is special because it requires it to be installed to run. However, I hate the idea of dependencies as the whole point of C is a compiled, no runtime build. So, in order to achieve that, we need to compile libzip in DaemonCraft. Here's a command once you enter the DaemonCraft code folder:

```
sudo apt update && sudo apt install -y build-essentials cmake zlib1g-dev libssl-dev curl libcurl4-openssl-dev libcurl4-gnutls-dev libssl-dev openssl
mkdir vendor && cd vendor

curl -L https://libzip.org/download/libzip-1.11.4.tar.gz -o libzip.tar.gz
tar -xzf libzip.tar.gz && cd libzip-1.11.4

cmake -B build \
  -DBUILD_SHARED_LIBS=OFF \
  -DENABLE_COMMONCRYPTO=OFF \
  -DENABLE_GNUTLS=OFF \
  -DENABLE_MBEDTLS=OFF \
  -DENABLE_OPENSSL=ON \
  -DENABLE_WINDOWS_CRYPTO=OFF \
  -DENABLE_BZIP2=OFF \
  -DENABLE_LZMA=OFF \
  -DENABLE_ZSTD=OFF \
  -DBUILD_TOOLS=OFF \
  -DBUILD_REGRESS=OFF \
  -DBUILD_EXAMPLES=OFF \
  -DBUILD_DOC=OFF

cmake --build build -j$(nproc)
```

When compiling, simply run this:
```
gcc -O2 -Wall \
  -Ivendor/libzip-1.11.4/lib \
  -Ivendor/libzip-1.11.4/build \
  $(find src -name "*.c") \
  vendor/libzip-1.11.4/build/lib/libzip.a \
  -lssl -lcrypto -lz -lcurl \
  -o daemoncraft
```

# License

I chose the BSD License for DaemonCraft because of the web server. DaemonCraft's web server is a direct branch of SpyderFly. SpyderFly uses the BSD License because even though at the time of me updating this, SpyderFly does not contain NGINX code right now, it might eventually. NGINX uses the BSD License, so for redundancy, SpyderFly and DaemonCraft both use the same license.


project started: 9/30/26
project released: TBD
