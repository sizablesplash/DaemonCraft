/*
 * Copyright (C) Sizable Splash
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.0.3"

int dmncrf_daemon(void)
{
  printf("\nFunctional, but not yet considered \"release ready\"\n\n");

  DIR *dir = opendir(instances);
  if (!dir)
  {
    printf("Failed to open instances directory\n");
    perror(instances);
  }

  else
  {
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) 
    {
      if (entry->d_name[0] == '.') continue;
      
      if (strcmp(entry->d_name, "index.php") == 0 || strcmp(entry->d_name, "index.html") == 0) continue;

      char inst_path[2048];
      char inst_name[1024];
      char pid_path[2048];
      struct stat st;

      snprintf(inst_name, sizeof(inst_name), "%s", entry->d_name);
      snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, inst_name);

      if (stat(inst_path, &st) != 0 || !S_ISDIR(st.st_mode))
      {
        continue;
      }

      inst_conf cfg = {0};

      snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);

      char pid_char[64];
      int pid_val = '\0';
      FILE *fp = fopen(pid_path, "r");

      if (pid_file(inst_path, entry->d_name, fp, pid_char, sizeof(pid_char)) == 0)
      {
        pid_val = atoi(pid_char);

        if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
        {
          printf("Instance '%s' is currently active\n", inst_name);
          continue;
        }

        else
        {
          if (inst_conf_file(entry->d_name, inst_path, &cfg) != 0) continue;

          if (strcmp(cfg.on_boot, "start") == 0)
          {
            if (strt_inst(inst_name, inst_path, &cfg, "-n") != 0) 
            {
              printf("Failed to start instance '%s'\n", inst_name);
            }

            else printf("Sucessfully started instance '%s'\n", inst_name);

            continue;
          }

          else printf("Instance '%s' is not to be started\n", inst_name);
        }
      }

      else
      {
        if (inst_conf_file(entry->d_name, inst_path, &cfg) != 0) continue;

        if (strcmp(cfg.on_boot, "start") == 0)
        {
          printf("Starting '%s'...\n", inst_name);

          if (strt_inst(inst_name, inst_path, &cfg, "-n") != 0)
          {
            printf("Failed to start instance '%s'\n", inst_name);
          }

          else printf("Sucessfully started instance '%s'\n", inst_name);

          continue;
        }

        else printf("Instance '%s' is not to be started\n", inst_name);
      }

      sleep(1);
    }

    closedir(dir);
  }

  return 0;
}