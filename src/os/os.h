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

/*
  #define DMNCRFT_ROOT "/home/daemoncraft"
  
  #define INSTNCES "/home/daemoncraft/instances"

  #define CONF_FOL "/home/daemoncraft/config"
  #define CONF_FILE "/home/daemoncraft/config/daemoncraft.conf"

  #define LOGS_FOL "/home/daemoncraft/logs"
  #define MAIN_LOGS "/home/daemoncraft/logs/daemoncraft"
  #define INSTNCES_LOGS "/home/daemoncraft/logs/instances"
*/

/**/
// for testing
  #define DMNCRFT_ROOT "src/web/daemoncraft"
  
  #define INSTNCES "src/web/daemoncraft/instances"

  #define CONF_FOL "src/web/daemoncraft/config"
  #define CONF_FILE "src/web/daemoncraft/config/daemoncraft.conf"

  #define LOGS_FOL "src/web/daemoncraft/logs"
  #define MAIN_LOGS "src/web/daemoncraft/logs/daemoncraft"
  #define INSTNCES_LOGS "src/web/daemoncraft/logs/instances"
//


  #define OS_TYPE "Debian"
  #define RUN_DIR "/run/daemoncraft"

  #define JDK_VERS "/usr/lib/daemoncraft/java-versions"
  /* /usr/lib/daemoncraft/java-versions/%s/bin/java */

#else

  #error "Unsupported version"

#endif


#endif