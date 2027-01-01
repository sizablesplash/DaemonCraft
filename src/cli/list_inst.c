/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.0.1"

void list_insts(void)
{
  DIR *dir = opendir(instances);
  if (dir == NULL)
  {
    printf("Failed to open instance directory\n");
    perror(instances);
    return;
  }

  printf("Daemoncraft instances:\n\n");
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) 
  {
    if (entry->d_name[0] == '.') continue;
    
    if (strcmp(entry->d_name, "index.php") == 0 || strcmp(entry->d_name, "index.html") == 0) continue;

    char inst_path[2048];
    char pid_path[2048];
    struct stat st;

    snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, entry->d_name);
    if (stat(inst_path, &st) != 0 || !S_ISDIR(st.st_mode))
    {
      continue;
    }

    snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, entry->d_name);

    const char *status = "\033[31mInactive\033[0m";
    char pid_char[64];
    int pid_val = '\0';
    FILE *fp = fopen(pid_path, "r");

    if (pid_file(inst_path, entry->d_name, fp, pid_char, sizeof(pid_char)) == 0)
    {
      pid_val = atoi(pid_char);

      if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
      {
        status = "\033[32mActive\033[0m";
      }
    }

    printf("  %-20s status: %-8s", entry->d_name, status);

    if (strcmp(status, "\033[32mActive\033[0m") == 0) printf(" PID: '%d'\n", pid_val);
    else printf("\n");
  }

  printf("\n");
  closedir(dir);
  return;
}