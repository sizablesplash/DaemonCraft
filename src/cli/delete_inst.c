/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

int rm_inst(const char *inst_path)
{
  DIR *dir = opendir(inst_path);
  
  if (!dir) 
  {
    printf("Failed to open instance directory. Instance may not exist. Path: '%s'\n", inst_path);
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
        status = rm_inst(full_path);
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