# DaemonCraft

DaemonCraft is a Minecraft server manager developed by Sizable Splash (me). As of right now with pre-releases, there is no GUI. When I feel the main CLI is setup and a back end API is configured, then a GUI will begin. Until then, it's strictly a CLI.

## Project status

If you ever want to see my latest progress on DaemonCraft, go to `project-notices` and my latest post will be there

## Web Server

DaemonCraft's web has Mongoose and SpyderFly. Mongoose is a ready to ship easy integrated web server. SpyderFly is my custom web server that--frankly--sucks. Not even close for a stable release. Subject to change.
https://github.com/cesanta/mongoose/
https://github.com/sizablesplash/SpyderFly

## Install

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

## Using DaemonCraft
DaemonCraft as of now is a CLI server manager. A GUI is down the road, but not until the core features get made.
DaemonCraft has two main parts: the CLI, and web server. The web server does almost nothing, and is just there. For any help, run `sudo daemoncraft -h`

I mentioned the web server, let's go over that first.

### Daemon & Web Server

Run `sudo daemoncraft -s` to access the daemon system and web server. Running it alone with nothing specified will start any instances set to start on boot before returning a zero.
Run `sudo daemoncraft -s -h` to see options.

`sudo daemoncraft -s --mongoose` starts the Mongoose web server; add `-v` at the end to see version number https://github.com/cesanta/mongoose/
`sudo daemoncraft -s --spyderfly` starts the SpyderFly web server; add `-v` at the end to see version number https://github.com/sizablesplash/SpyderFly

### CLI

The CLI as of right now is the main focus. Everything goes through `sudo daemoncraft -m` Running it alone will bring you to the standard CLI function. However, fair warning, I mostly test DaemonCraft by bypassing it. If there are any issues, it's because I forgot to update it. Let me know if that's the case or if there's a "segmentation fault". Run `sudo daemoncraft -m -h` for help.

What did I mean by "bypass"? Well, I usually do everything outside the CLI. It's hard to explain what I mean, but I'll just show you. All of the commands I will be showing are via the bypass, and can be done in similar ways in the CLI. For CLI help, run `help` once you enter the CLI.
To create an instance via this bypass, run `sudo daemoncraft -m --create [inst_name]` but replace the `[inst_name]` with your instance name. (Heads up, any mention of `[inst_name]` is to be replaced by the actual instance name.) Running this walks you through the standard instance creator, but we can take this a step further. If you add all the details before hand, it skips all the prompts. Here's what I mean. Here's a template:
for Java, run `sudo daemoncraft -m --create [inst_name] java [version] [mod_loader] [minimum ram (MB)] [maximum ram (MB)]` or `sudo daemoncraft -m --create [inst_name] bedrock [version (latest or preview)]` for Bedrock. Add at the end `-y` if you want to skip all the prompts and have the instance start after creation. Here's two examples. One for Java, and one for Bedrock:
`sudo daemoncraft -m --create example java 26.4 vanilla 2000 4000 -y`
`sudo daemoncraft -m --create example bedrock latest -y`
Bedrock was a tricky one. I needed to add a way where it could get the zip file and also output the version in the config. Luckily, it works. I'll get into updating versions later. If you ever need help during the creation part, run `sudo dameoncraft -m --create -h`

To start an instance, it's very simple: `sudo daemoncraft -m --start [inst_name]` Add `-y` at the end to enter the instance console automatically, or `-n` to skip the prompt.

Stopping an instance is also very simple: `sudo daemoncraft -m --stop [inst_name]` Nothing more to say, it stops the instance.

To resume an active instance console/terminal, run `sudo daemoncraft -m --resume [inst_name]` When ready to exit, press `ctrl + D` on your keyboard.

To see an instance's status, run `sudo daemoncraft -m --status [inst_name]` It'll list whether it's active or not. If active, it'll list PID and port number.

Deleting an instance is very straight forward. Run `sudo daemoncraft -m --delete [inst_name]` to delete an instance. Add `-y` at the end to bypass the enter prompt.

To see all instances, run `sudo daemoncraft -m --list` It'll list whether or not they are currently active and their PID number.

One thing I love about NGINX is its testing feature. I made a similar feature to it for DaemonCraft. Run `sudo daemoncraft -m -t` to test all, or add an instance name at the end for a specific instance. If you want to see the whole config with it, put `-T` instead.


The next two features I just want to mention as they are in the code, but not ready for release.


To update an instance, run `sudo daemoncraft -m --update [inst_name]` Primarily currently for updating a Bedrock instance to a newer version.

If you need to edit the config in any way, run `sudo daemoncraft -m --config [inst_name]` Run `sudo daemoncraft -m --config -h` for help.


Any other questions, feel free to ask in the Discord server. Thank you for choosing DaemonCraft.

## Compiling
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

When compiling, there are two ways. First, GCC:
```
gcc -O2 -Wall \
  -Ivendor/libzip-1.11.4/lib \
  -Ivendor/libzip-1.11.4/build \
  $(find src -name "*.c") \
  vendor/libzip-1.11.4/build/lib/libzip.a \
  -lssl -lcrypto -lz -lcurl \
  -o daemoncraft
```

second: makefile. Just enter the directory you have cloned the repo to and run `sudo make` There's sub-versions for it. Running `sudo make` outputs the binary in `objs/daemoncraft` but you can run `sudo make test` to output it to `/usr/sbin/daemoncraft`

## License
### GPL v2

I chose the GPL out of force. The web server for DaemonCraft as of right now uses Mongoose.
https://github.com/cesanta/mongoose/tree/master
Mongoose uses the GPL, and the GPL is strict with its modification and distribution. Eventually, it's likely the web server will change to the BSD license. That will only happen when the web server changes to something else.

DaemonCraft also uses parts of NGINX for its config reader; see LICENSE.nginx for the BSD-2-Clause license.

project started: 9/30/26
Pre-release date: 12/8/26
project released: TBD
