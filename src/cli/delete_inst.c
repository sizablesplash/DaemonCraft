/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.0.1"

int rm_inst(const char *inst_name, const char *inst_path)
{
  char pid_char[64];
  char pid_path[1024];
  int pid_val = '\0';
  
  snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);

  FILE *fp = fopen(pid_path, "r");

  if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) == 0)
  {
    pid_val = atoi(pid_char);

    if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
    {
      wrte_log("Instance '%s' is currently running. PID: '%d'\n", inst_name, pid_val);
      return -1;
    }
  }

  DIR *dir = opendir(inst_path);
  
  if (!dir) 
  {
    wrte_log("Failed to open instance directory. Instance may not exist. Path: '%s'\n", inst_path);
    return -1;
  }

  struct dirent *entry;
  int status = 0;

  while ((entry = readdir(dir)) != NULL)
  {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

    size_t len = strlen(inst_path) + strlen(entry->d_name) + 2;
    char *full_path = malloc(len);
    
    if (!full_path)
    {
      status = -1;
      break;
    }

    snprintf(full_path, len, "%s/%s", inst_path, entry->d_name);

    struct stat statbuf;
    if (lstat(full_path, &statbuf) == 0)
    {
      if (S_ISDIR(statbuf.st_mode)) 
      {
        status = rm_inst(NULL, full_path);
      }

      else
      {
        status = unlink(full_path);
      }
    } 
    else
    {
      status = -1;
    }

    free(full_path);
    if (status != 0)
    {
      break;
    }
  }

  closedir(dir);

  if (status == 0)
  {
    status = rmdir(inst_path);
  }

  return status;
}