/*
 * Copyright (C) SizableSplash 2026
 */

#ifndef OS_H
#define OS_H

#if defined(linux)

  #include <unistd.h>
  #include <dirent.h>
  #include <signal.h>
  #include <sys/stat.h>
  #include <sys/types.h>
  #include <sys/ioctl.h>
  #include <errno.h>
  #include <fcntl.h>
  #include <poll.h>
  #include <sys/socket.h>
  #include <sys/un.h>
  #include <sys/wait.h>

#define CONF_FILE "/home/daemoncraft/config/daemoncraft.conf"

  // /usr/lib/daemoncraft/java-versions/%s/bin/java

#else

  #error "Unsupported version"

#endif


#endif