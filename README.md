# DaemonCraft

DaemonCraft is a Minecraft server manager developed by Sizable Splash (me). As of right now with pre-releases, there is no GUI. When I feel the main CLI is setup and a back end API is configured, then a GUI will begin. Until then, it's strictly a CLI.
As of the time of me updating this (12/21/26), DaemonCraft has three pre-releases under its belt. The GUI has not been officially integrated. The web server is there, but that's it. For the web server, as of right now, there are two versions: SpyderFly, and NGINX.

# Web Server

DaemonCraft's web has NGINX and SpyderFly. As of right now, SpyderFly is not even close to ready for a release, nor is it usable for DaemonCraft, but the code is in DaemonCraft. The other is NGINX. The NGINX branch has not been added to a release yet as it's something I started after v0.1.1. The NGINX branch is a slightly modified version of NGINX I do not yet have on the GitHub. You will not find it on this repository, and that is because I'd like to change some things before I add it.

# Install

There are two ways to install DaemonCraft. First, via apt:

```
sudo apt install curl gpg -y
curl -fsSL https://repo.sizablesplash.com/pubkey.gpg | sudo gpg --dearmor -o /etc/apt/trusted.gpg.d/sizablesplash.gpg
echo "deb [arch=amd64 signed-by=/etc/apt/trusted.gpg.d/sizablesplash.gpg] https://repo.sizablesplash.com/daemoncraft stable main" | sudo tee /etc/apt/sources.list.d/daemoncraft.list
sudo apt update
sudo apt install daemoncraft -y
```
I do not recommend you install this way as of now. Until v1.0 comes out, everything is subject to change and updates can break that. So, just download the deb package.

Second: download the deb package. Either via GitHub or https://repo.sizablesplash.com/daemoncraft/pool/main/ you can download it, and install.

# Using DaemonCraft
I'm still working on features, and my target is release 1.0 to have a complete CLI. As of right now, there is no Daemon system (the name is a lie!), and no web. The build for the web server exists in the code, but is buggy at best. Accessible via sudo daemoncraft -s.

DaemonCraft as of right now is a purely CLI interface. You can create an instance, stop an instance, and resume an instance's console. Pick your edition, version, and ram allocation for Java. The prompts will ask you for a mod loader, but no matter what you put, as of right now, it is a vanilla only manager. Thank you for supporting DaemonCraft early on.

DaemonCraft has a standard CLI accessible via running `sudo daemoncraft -m` but I need to update it. Most of DaemonCraft runs through the standard command flags. The main are as follows:

`sudo daemoncraft -m --create [instance_name]`
Walks you through the standard instance creator. You can bypass the creator by inputting it all before hand. For Java, it would go like this: `sudo daemoncraft -m --create [inst_name] java [version] [mod_loader] [minimum ram (MB)] [maximum ram (MB)]` or `sudo daemoncraft -m --create [inst_name] bedrock [version (latest or preview)]` for Bedrock. At the end, you will be asked if you want to start it. If you want to start it automatically, add a `-y` to the end of your create command.

`sudo daemoncraft -m --start [inst_name]`
Starts the instance in question. It first reads through the instance's config file, and to bypass that, add everything just like a create command first.

`sudo daemoncraft -m --stop [inst_name]`
Reads the PID file, and kills it.

`sudo daemoncraft -m --resume [inst_name]`
Screens you into the instance console similar to tmux or GNU screen. Press ctrl + D to exit whenever.

`sudo daemoncraft -m --delete [inst_name]`
Deletes an instance. Add -y at the end if you want to bypass the enter prompt.

Any other questions, feel free to ask in the Discord server. Thank you for choosing DaemonCraft.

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

12/14/26
DaemonCraft also has a feature for a web server that is a stripped down version of NGINX. It's off GitHub for now, but may be used and integrated in the releases eventually. For now, just remove line 17 in `src/web/web.h` that has the NGINX header, and remove line 34 in `src/core/main.c` where it has the NGINX web server start.

# License

I chose the BSD License for DaemonCraft because of the web server. DaemonCraft's web server is a direct modified version of NGINX. NGINX uses the BSD License. There's also an option for SpyderFly and even though as of right now, SpyderFly does not contain NGINX source code, it may down the road. For redundancy, the BSD-2-Clause license.


project started: 9/30/26
Pre-release date: 12/8/26
project released: TBD
