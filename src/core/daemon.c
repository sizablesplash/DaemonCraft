/*
 * Copyright (C) Sizable Splash
 */

#include "../daemoncraft.h"

int dmncrf_daemon(int argc, char *argv[])
{
  DIR *dir = opendir(INSTNCES);
  if (!dir)
  {
    printf("Failed to open instance directory\n");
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
      snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, inst_name);

      printf("Instance '%s'\n", inst_name);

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

      sleep(2);
    }

    closedir(dir);
  }


  if (argc == 3 && strcmp(argv[2], "--daemon") == 0)
  {
    if (dmncrf_daemon(argc, argv) != 0)
    {
      printf("Failed to start Daemon\n");
      return -1;
    }
  }

  else if (argc >= 3 && strcmp(argv[2], "--nginx") == 0)
  {
    if (argc >= 4 && strcmp(argv[3], "-v") == 0)
    {
      printf("NGINX DameonCraft branch version: %s\n", NGINX_VERSION);
      return 0;
    }

    if (ngx_dmncrft_branch(1, argv) != 0)
    {
      printf("Failed to start NGINX DaemonCraft branch\n");
      return -1;
    }
  }

  else if (argc >= 3 && strcmp(argv[2], "--spyderfly") == 0)
  {
    if (argc >= 4 && strcmp(argv[3], "-v") == 0)
    {
      printf("SpyderFly DaemonCraft branch version: %s\n", SPYDRFLY_VERSION);
      return 0;
    }

    if (spydrfly() != 0)
    {
      printf("Failed to start SpyderFly DameonCraft branch\n");
      return -1;
    }
  }

  else if (argc >= 3 && strcmp(argv[2], "-h") == 0)
  {
    printf
    (
      "DaemonCraft Daemon System:\n\n"

      "  '--nginx'        Starts the DaemonCraft NGINX branch\n"
      "  '--spyderfly'    Starts the DaemonCraft SpyderFly branch\n"
      "  '--daemon'       Main daemon intended for startup\n"
    );
  }

  else if (argc >= 3)
  {
    printf("Unkown argument: '%s'\n", argv[2]);
    return -1;
  }

  else
  {
    return 0;
  }

  return 0;
}