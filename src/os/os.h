#ifndef OS_H
#define OS_H

#if defined(linux)


  #include <unistd.h>

/*
  #define DMNCRFT_ROOT "/home/daemoncraft"
  
  #define INSTNCES "/home/daemoncraft/instances"

  #define CONF_FOL "/home/daemoncraft/config"
  #define CONF_FILE "/home/daemoncraft/config/daemoncraft.conf"

  #define LOGS_FOL "/home/daemoncraft/logs"
  #define MAIN_LOGS "/home/daemoncraft/logs/daemoncraft"
  #define INSTNCES_LOGS "/home/daemoncraft/logs/instances"
*/

// for testing
  #define DMNCRFT_ROOT "web/daemoncraft"
  
  #define INSTNCES "web/daemoncraft/instances"

  #define CONF_FOL "web/daemoncraft/config"
  #define CONF_FILE "web/daemoncraft/config/daemoncraft.conf"

  #define LOGS_FOL "web/daemoncraft/logs"
  #define MAIN_LOGS "web/daemoncraft/logs/daemoncraft"
  #define INSTNCES_LOGS "web/daemoncraft/logs/instances"


#else

  #error "Unsupported version"

#endif


#endif