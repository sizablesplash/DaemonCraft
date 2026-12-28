#include "../daemoncraft.h"

int inst_status(const char *inst_name, const char *inst_path)
{
  const char *status = "\033[31mInactive\033[0m";
  char pid_char[1024], pid_path[1024];
  snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);
  FILE *fp = fopen(pid_path, "r");

  if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) == 0)
  {
    int pid = atoi(pid_char);

    if (kill((pid_t)pid, 0) == 0 || errno == EPERM)
    {
      status = "\033[32mActive\033[0m";
    }
  }

  printf("  \n%s:    Status: %s", inst_name, status);

  if (strcmp(status, "\033[32mActive\033[0m") == 0) printf("  PID: '%s'\n\n", pid_char);
  else printf("\n\n");

  // add a way to do port and player count too
  
  return 0;
}