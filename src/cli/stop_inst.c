/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.1.1"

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

void stop_all(void)
{
  DIR *dir = opendir(instances);
  if (dir == NULL)
  {
    printf("Failed to open instance directory\n");
    return;
  }

  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) 
  {
    if (entry->d_name[0] == '.') continue;
    
    if (strcmp(entry->d_name, "index.php") == 0 || strcmp(entry->d_name, "index.html") == 0) continue;

    char inst_name[1024], inst_path[1024];
    char pid_path[2048];
    struct stat st;

    snprintf(inst_name, sizeof(inst_name), "%s", entry->d_name);
    snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, inst_name);
    if (stat(inst_path, &st) != 0 || !S_ISDIR(st.st_mode))
    {
      continue;
    }

    snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);

    char pid_char[64];
    int pid_val = '\0';
    FILE *fp = fopen(pid_path, "r");

    if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) == 0)
    {
      pid_val = atoi(pid_char);

      if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
      {
        if (stop_inst(inst_name, inst_path) != 0) printf("Failed to stop instance '%s'\n", inst_name);

        else printf("Sucessfully stopped instance '%s'\n", inst_name);
      }

      else printf("Instance '%s' is not running\n", inst_name);
    }

    else printf("Instance '%s' is not running\n", inst_name);
  }

  closedir(dir);
  printf("\nAll instances stopped\n\n");

  return;
}