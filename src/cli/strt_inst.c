#include "../daemoncraft.h"
#include <stdlib.h>
#include <tlpi/tlpi_hdr.h>

int strt_inst(const char *inst_name, const char *inst_path, const char *edition, const char *version, const char *mod, const char *min, const char *max)
{
  pid_t pid = fork();

  if (pid < 0)
  {
    printf("Failed to fork\n");
    return -1;
  }

  else if (pid == 0)
  {
    chdir(inst_path);

    char xms[64], xmx[64];
    snprintf(xms, sizeof(xms), "-Xms%s", min);
    snprintf(xmx, sizeof(xmx), "-Xmx%s", max);

    if (execlp("java", xms, xmx, "-jar", "server.jar", "nogui", NULL) != 0)
    {
      printf("Failed to start instance '%s'\n", inst_name);
      EXIT_FAILURE;
    }

    else printf("Sucessfully started instance '%s'\n", inst_name);
    exit(1);
  }

  return 0;
}