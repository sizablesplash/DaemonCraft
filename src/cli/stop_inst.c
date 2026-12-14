/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

int stop_inst(const char *inst_name, const char *inst_path)
{
  char pid_char[64], pid_file_path[1024];
  snprintf(pid_file_path, sizeof(pid_file_path), "%s/%s.pid", inst_path, inst_name);
  int pid_val = '\0';
  FILE *fp = fopen(pid_file_path, "r");

  if (pid_file(inst_path, NULL, fp, pid_char, sizeof(pid_char)) == 0)
  {
    pid_val = atoi(pid_char);

    if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
    {
      if (kill(pid_val, SIGTERM) != 0)
      {
        printf("Failed to stop instance '%s' may not be running\n", inst_name);

        if (remove(pid_file_path) != 0) printf("Failed to remove PID file path\n");
        
        return -1;
      }

      else printf("Sucessfully stopped instance '%s'\n", inst_name);

      if (remove(pid_file_path) != 0) printf("Failed to remove PID file path\n");

      return 0;
    }

    else
    {
      printf("Instance '%s' is not running\n", inst_name);

      if (remove(pid_file_path) != 0) printf("Failed to remove PID file path\n");

      return -1;
    }
  }

  else
  {
    printf("Instance '%s' is not running\n", inst_name);
    return -1;
  }

  return 0;
}