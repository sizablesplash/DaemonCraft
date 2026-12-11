/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

int stop_inst(const char *inst_name, const char *inst_path)
{
  char pid_char[64], pid_file_path[1024];
  snprintf(pid_file_path, sizeof(pid_file_path), "%s/%s.pid", inst_path, inst_name);
  FILE *fp = fopen(pid_file_path, "r");

  if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) != 0) return -1;

//  printf("PID before atoi: %s\n", pid_char);
  int pid = atoi(pid_char);
//  printf("PID after atoi: %d\n", pid);

  if (kill(pid, SIGTERM) != 0)
  {
    printf("Failed to stop instance '%s' may not be running\n", inst_name);

    if (remove(pid_file_path) != 0) printf("Failed to remove PID file path\n");
    
    return -1;
  }

  printf("Sucessfully stopped instance '%s'\n", inst_name);

  if (remove(pid_file_path) != 0) printf("Failed to remove PID file path\n");

  return 0;
}