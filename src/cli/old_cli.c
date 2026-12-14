/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

char cmd[512];

void old_cli(void)
{
  TODO: // remove this
  printf("\033[94mThis CLI is a little outdated, I need to update it, so for now it's not used\033[0m\n\n");
  return;
  //

  printf
  (
    "Welcome to the DaemonCraft CLI manager!\n\n"

    "Run 'help' to see commands\n\n"
  );

  while (1)
  {
    printf(">>> ");
    
    fgets(cmd, sizeof(cmd), stdin);
    cmd[strcspn(cmd, "\r\n")] = '\0';

    if
    (
      strcmp(cmd, "exit") == 0 ||
      strcmp(cmd, "quit") == 0 ||
      strcmp(cmd, "q") == 0
    )
    {
      printf("Exiting DaemonCraft CLI manager...\n\n");
      break;
    }

    else if (strcmp(cmd, "help") == 0)
    {
      printf(
        "DaemonCraft CLI manager\n\n"

        "'help'\n"
        "  -Lists commands\n"
        "'ls'\n"
        "  -lists current instances\n"

        "'create [inst_name]'\n"
        "  -Creates an instance\n"

        "'start [inst_name]'\n"
        "  -starts an instance\n"

        "'stop [inst_name]'\n"
        "  -stops an instance\n"
        
        "'delete [inst_name]'\n"
        "  -deletes an instance\n"

        "'quit'\n"
        "  -Exits the CLI\n"
        "\n"
      );
    }

    else if (strcmp(cmd, "ls") == 0)
    {
      DIR *dir = opendir(INSTNCES);
      if (dir == NULL)
      {
        printf("Failed to open instance directory\n");
        continue;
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
      continue;
    }

    else if (strncmp(cmd, "create ", 7) == 0)
    {
      char *inst_name = cmd + 7;
      char inst_path[1024];
      snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, inst_name);
      struct stat st;
      if (stat(inst_path, &st) == 0)
      {
        printf("Instance of the same name '%s' already exists\n", inst_name);
        continue;
      }

      if (crt_inst(inst_name, inst_path) != 0)
      {
        printf("Failed to create instance\n");
        continue;
      }
      else printf("Instance sucessfully created\n");
    }

    else if (strncmp(cmd, "start ", 6) == 0)
    {
      char *inst_name = cmd + 6;
      char inst_path[1024];
      snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, inst_name);
      struct stat st;
      if (stat(inst_path, &st) != 0)
      {
        printf("%s does not exist\n", inst_name);
        continue;
      }

      inst_conf cfg = {0};

      if (inst_conf_file(inst_name, inst_path, &cfg) < 0)
      {
        printf("Failed to start instance '%s'\n", inst_name);
        continue;
      }

      else printf("Started instance '%s'\n", inst_name);
    }

    else if (strncmp(cmd, "stop ", 5) == 0)
    {
      char *inst_name = cmd + 5;
      char inst_path[1024];
      snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, inst_name);
      struct stat st;
      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", inst_name);
        continue;
      }

      if (stop_inst(inst_name, inst_path) != 0)
      {
        printf("Failed to stop instance '%s'\n", inst_name);
        continue;
      }

      else printf("Sucessfully stopped instance '%s'\n", inst_name);

      continue;
    }

    else if (strncmp(cmd, "delete ", 7) == 0 || strncmp(cmd, "remove ", 7) == 0)
    {
      char *inst_name = cmd + 7;
      char inst_path[1024];
      snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, inst_name);
      struct stat st;
      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", inst_name);
        continue;
      }

      char dl;
      printf("Are you sure you want to delete instance '%s'? (y/n): ", inst_name);
      scanf("%c", &dl);

      if (dl == 'n' || dl == 'N')
      {
        printf("not deleting '%s'\n", inst_name);
        continue;
      }

      if (rm_inst(inst_path) == 0) printf("Sucessfully deleted '%s'\n", inst_name);
      else printf("Failed to delete '%s'\n", inst_name);
      
      continue;
    }

    else if (strcmp(cmd, "") == 0 || strcmp(cmd, " ") == 0) continue;

    else printf("'%s' not a valid command\n", cmd);
  }

  return;
}