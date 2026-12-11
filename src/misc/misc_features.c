/*
 * Copyright (C) SizableSplash 2026
*/

#include "../daemoncraft.h"

int list_insts(void)
{
  printf("\nUh... This doesn't work rn, and I'm too lazy to fix it rn\n\n");
  return -1;




  DIR *dir = opendir(INSTNCES);
  if (dir == NULL)
  {
    printf("Failed to open instance directory\n");
    return -1;
  }

  printf("Daemoncraft instances:\n\n");
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) 
  {
    if (entry->d_name[0] == '.') continue;
    if (strcmp(entry->d_name, "index.php") == 0) continue;
    printf("'%s'\n", entry->d_name);
  }

  printf("\n");
  closedir(dir);
  return 0;
}

int active_insts(void)
{
  printf("\nUh... this doesn't work right now, and I'm too lazy to fix it right now\n\n");
  return 0;

  DIR *dir = opendir(INSTNCES);

  if (dir == NULL)
  {
    printf("Failed to open instance directory\n");
    return -1;
  }

  printf("Daemoncraft active instances:\n\n");

  struct dirent *entry;
  int status = 0;

  while ((entry = readdir(dir)) != NULL) 
  {
    char pid[1024];
    snprintf(pid, sizeof(pid), "%s.pid", entry->d_name);

    if (entry->d_name[0] == '.') continue;

    if (strcmp(entry->d_name, "index.php") == 0) continue;

    if (strcmp(entry->d_name, pid) == 0)
    {
      char pid_path[1024], pid_char[1024];
      snprintf(pid_path, sizeof(pid_path), "%s/%s/%s.pid", INSTNCES, entry->d_name, entry->d_name);
      FILE *fp = fopen(pid_path, "r");

      if (pid_file(NULL, NULL, fp, pid_char, sizeof(pid_char)) != 0)
      {
        continue;
      }
    }

    size_t len = strlen(INSTNCES) + strlen(entry->d_name) + 2;
    char *full_path = malloc(len);
    
    if (!full_path)
    {
      status = -1;
      break;
    }

    snprintf(full_path, len, "%s/%s", INSTNCES, entry->d_name);

    struct stat statbuf;

    if (lstat(full_path, &statbuf) == 0)
    {
      if (S_ISDIR(statbuf.st_mode)) 
      {
        status = active_insts();
      }
    }

    else continue;
  }

  printf("\n");
  closedir(dir);
  return 0;
}