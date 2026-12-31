/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "2.5.7"

static int parse_cli_line(char *line, char *argv[], int max_args)
{
  int argc = 0;
  char *p = line;

  while (*p != '\0' && argc < max_args)
  {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
    {
      p++;
    }

    if (*p == '\0')
    {
      break;
    }

    argv[argc++] = p;

    while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n')
    {
      p++;
    }

    if (*p != '\0')
    {
      *p = '\0';
      p++;
    }
  }

  return argc;
}

void cli(void)
{
  printf
  (
    "\n"
    "DaemonCraft CLI Manager!\n\n"

    "Run 'help' to see help commands or 'q' to exit\n\n"
  );

  while (1)
  {
    char cmd[1024];
    char *argv[32];
    printf("\033[96m>>> \033[0m");

    if (fgets(cmd, sizeof(cmd), stdin) == NULL)
    {
      printf("\n\nExiting now...\n\n");
      break;
    }

    int argc = parse_cli_line(cmd, argv, 32);

    struct stat st;

    if (argc == 0) continue;

    else if 
    (
      strcmp(argv[0], "q") == 0 ||
      strcmp(argv[0], "Q") == 0 ||
      strcmp(argv[0], "exit") == 0 ||
      strcmp(argv[0], "quit") == 0
    ) {
      printf("Exiting now...\n");
      break;
    }

    else if (strcmp(argv[0], "help") == 0)
    {
      printf
      (
        "DaemonCraft CLI manager helper:\n\n"

        "  'help'                Lists this helper\n"
        "  'test'                Tests config files; add instance name at the end to test a specific config\n"
        "  'TEST'                Lists config details with test; add instance name at the end to test a specific config\n"

        "\n"

        "  'list'                 Lists instances and their status\n"
        "  'start [inst_name]'    Starts an instance\n"
        "  'stop [inst_name]'     Stops an active instance\n"
        "  'resume [inst_name]'   Allows you to resume the active console of an instance\n"
        "  'status [inst_name]'   Lists an instance status\n"
        "  'create [inst_name]'   Walks you through creating an instance. Run '--create -h' for help\n"
        "  'delete [inst_name]'   Deletes an instance\n"
        "  'update [inst_name]'   Updates an instance\n"
        "  'config [inst_name]'   Change an instance config easily\n"
        "  'info [inst_name]'     Lists instance DaemonCraft information\n"

        "\nFor more detail, visit the README at the GitHub https://github.com/sizablesplash/DaemonCraft\n\n"
      );

      continue;
    }

    else if (strcmp(argv[0], "test") == 0)
    {
      if (argc == 1)
      {
        test_all_conf(argv[2]);
        continue;
      }

      char inst_path[1024];
      snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, argv[1]);

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      inst_conf cfg = {0};
      if (inst_conf_file(argv[1], inst_path, &cfg) != 0) continue;
      else continue;
    }

    else if (strcmp(argv[0], "TEST") == 0)
    {
      if (argc == 1)
      {
        test_all_conf(argv[2]);
        continue;
      }

      char inst_path[1024];
      snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, argv[1]);

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      inst_conf cfg = {0};
      if (inst_conf_file(argv[1], inst_path, &cfg) != 0) continue;

      list_conf(&cfg);

      continue;
    }

    char inst_path[1024];
    snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, argv[1]);

    if (strcmp(argv[0], "create") == 0)
    {
      if (argc == 1)
      {
        printf("Instance name must be specified. Run 'create -h' to see help\n");
        continue;
      }

      else if (strcmp(argv[1], "-h") == 0)
      {
        printf
        (
          "DaemonCraft instance creator helper:\n\n"

          "  Creating a Java instance: 'create [instance name] java [version number] [mod loader (or 'vanilla' for a vanilla server)] [minimum ram] [maximum ram]'\n"
          
          "\n"
          
          "  Creating a Bedrock instance: 'create [instance name] bedrock [put 'latest' or 'preview' depending on what you want]'\n"
          
          "\n"

          "Add '-y' at the end of each if you want it to start after creation\n"
        );

        continue;
        TODO: // Add modded server support
      }

      if (argc == 2)
      {
        if (stat(inst_path, &st) == 0)
        {
          printf("Instance '%s' already exists at '%s'\n", argv[1], inst_path);
          continue;
        }

        if (crt_inst(argv[1], inst_path) != 0)
        {
          printf("Failed to create instance '%s'\n", argv[1]);
          continue;
        }

        else printf("Sucessfully created instance '%s'\n", argv[1]);

        continue;
      }

      else if (argc >= 3)
      {
        if (stat(inst_path, &st) == 0)
        {
          printf("Instance '%s' already exists at '%s'\n", argv[1], inst_path);
          continue;
        }

        if (strcmp(argv[2], "java") == 0 || strcmp(argv[2], "Java") == 0)
        {
          if (argc < 7)
          {
            printf
            (
              "Missing or invalid directives\n"
              "Example command: '%s %s %s 26.4 vanilla 2000 4000'\n",
              argv[0], argv[1], argv[2]
            );

            continue;
          }

          if (argc >= 8 && strcmp(argv[7], "-y") == 0)
          {
            if (write_conf(inst_path, argv[1], "java", argv[3], argv[4], argv[5], argv[6], argv[7], argc) != 0)
            {
              printf("Failed to create instance '%s'\n", argv[1]);
              continue;
            }

            else printf("Sucessfully created instance '%s'\n", argv[1]);

            continue;
          }

          printf
          (
            "Config read:\n\n"

            "  Name: '%s'\n"
            "  Edition: 'java'\n"
            "  Version: '%s'\n"
            "  mod loader: '%s'\n"
            "  Minimum ram: '%s'\n"
            "  Maximum ram: '%s'\n"

            "\nPress enter if this looks correct or enter 'q' to exit: ",
            argv[1], argv[3], argv[4], argv[5], argv[6]
          );

          char c[10];
          fgets(c, sizeof(c), stdin);
          c[strcspn(c, "\r\n")] = '\0';

          if (strcmp(c, "q") == 0 || strcmp(c, "Q") == 0 || strcmp(c, "quit") == 0 || strcmp(c, "Quit") == 0)
          {
            printf("Not creating instance, exiting now...\n");
            continue;
          }

          if (write_conf(inst_path, argv[1], "java", argv[3], argv[4], argv[5], argv[6], NULL, argc) != 0)
          {
            printf("Failed to create instance '%s'\n", argv[1]);
            continue;
          }

          else printf("Sucessfully created instance '%s'\n", argv[1]);

          continue;
        }

        else if (strcmp(argv[2], "bedrock") == 0 || strcmp(argv[2], "Bedrock") == 0)
        {
          if (argc < 4)
          {
            printf
            (
              "Missing or invalid directives\n"
              "Example command: '%s %s %s latest'\n",
              argv[0], argv[1], argv[2]
            );

            continue;
          }

          if (argc >= 5 && strcmp(argv[4], "-y") == 0)
          {
            if (write_conf(inst_path, argv[1], "bedrock", argv[3], NULL, NULL, NULL, argv[4], argc) != 0)
            {
              printf("Failed to create instance '%s'\n", argv[1]);
              continue;
            }

            else printf("Sucessfully created instance '%s'\n", argv[1]);

            continue;
          }

          printf
          (
            "Config read:\n\n"

            "  Name: '%s'\n"
            "  Edition: 'bedrock'\n"
            "  Version: '%s'\n"

            "\nPress enter if this looks correct or enter 'q' to exit: ",
            argv[1], argv[3]
          );

          char c[10];
          fgets(c, sizeof(c), stdin);
          c[strcspn(c, "\r\n")] = '\0';

          if (strcmp(c, "q") == 0 || strcmp(c, "Q") == 0 || strcmp(c, "quit") == 0 || strcmp(c, "Quit") == 0)
          {
            printf("Not creating instance, exiting now...\n");
            continue;
          }

          if (write_conf(inst_path, argv[1], "bedrock", argv[3], NULL, NULL, NULL, NULL, argc) != 0)
          {
            printf("Failed to create instance '%s'\n", argv[1]);
            continue;
          }

          else printf("Sucessfully created instance '%s'\n", argv[1]);

          continue;
        }

        else
        {
          printf("Error! Unknown edition: '%s'\n", argv[2]);
          continue;
        }

        continue;
      }

      continue;
    }

    else if (strcmp(argv[0], "delete") == 0)
    {
      if (argc == 1)
      {
        printf("Instance name not specified\n");
        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      if (strcmp(argv[1], "DaemonDeck") == 0)
      {
        printf("WARNING!!!! Are you sure you want to delete DaemonDeck? y/n: ");
        char c[10];
        fgets(c, sizeof(c), stdin);
        c[strcspn(c, "\r\n")] = '\0';

        if (strcmp(c, "n") == 0 || strcmp(c, "N") == 0 || strcmp(c, "No") == 0 || strcmp(c, "NO") == 0)
        {
          printf("Not deleting %s...\n", argv[1]);
          continue;
        }

        if (rm_inst(argv[1], inst_path) != 0)
        {
          printf("Failed to delete instance '%s'\n", argv[1]);
          continue;
        }

        else printf("Sucessfully deleted instance '%s'\n", argv[1]);

        continue;
      }

      if (argc >= 3 && strcmp(argv[2], "-y") == 0)
      {
        if (rm_inst(argv[1], inst_path) != 0)
        {
          printf("Failed to delete instance '%s'\n", argv[1]);
          continue;
        }

        else printf("Sucessfully deleted instance '%s'\n", argv[1]);

        continue;
      }

      printf("Are you sure you want to delete instance '%s'? y/n: ", argv[3]);

      char c[10];
      fgets(c, sizeof(c), stdin);
      c[strcspn(c, "\r\n")] = '\0';

      if (strcmp(c, "y") == 0 || strcmp(c, "Y") == 0 || strcmp(c, "Yes") == 0 || strcmp(c, "yes") == 0)
      {
        if (rm_inst(argv[1], inst_path) != 0)
        {
          printf("Failed to delete instance '%s'\n", argv[3]);
          continue;
        }

        else printf("Sucessfully deleted instance '%s'\n", argv[3]);

        continue;
      }

      else printf("Not deleting instance '%s'...\n", argv[3]);
    }

    else if (strcmp(argv[0], "start") == 0)
    {
      if (argc == 1)
      {
        printf("Instance name not specified\n");
        continue;
      }

      if (strcmp(argv[1], "--all") == 0)
      {
        printf("Starting all instances...\n");

        start_all();

        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("instance '%s' does not exist\n", argv[1]);
        continue;
      }

      inst_conf cfg = {0};

      if (inst_conf_file(argv[1], inst_path, &cfg) != 0) continue;

      if (argc >= 3)
      {
        if (strt_inst(argv[1], inst_path, &cfg, argv[2]) < 0)
        {
          printf("Failed to start instance '%s'\n", argv[1]);
          continue;
        }

        else printf("Sucessfully started instance '%s'\n", argv[1]);
      }

      else
      {
        if (strt_inst(argv[1], inst_path, &cfg, "placeholder") < 0)
        {
          printf("Failed to start instance '%s'\n", argv[1]);
          continue;
        }

        else printf("Sucessfully started instance '%s'\n", argv[1]);
      }

      continue;
    }

    else if (strcmp(argv[0], "stop") == 0)
    {
      if (argc == 1)
      {
        printf("Instance name not specified\n");
        continue;
      }

      if (strcmp(argv[1], "--all") == 0)
      {
        printf("Stopping all instances...\n");

        stop_all();

        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      if (stop_inst(argv[1], inst_path) != 0)
      {
        printf("Failed to stop instance '%s'\n", argv[1]);
      }

      else printf("Sucessfully stopped instance '%s'\n", argv[1]);
      continue;
    }

    else if (strcmp(argv[0], "resume") == 0)
    {
      if (argc == 1)
      {
        printf("Instance name is not specified\n");
        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      if (resume_inst(argv[1], inst_path) != 0)
      {
        printf("Failed to resume instance '%s' instance may not be running\n", argv[1]);
      }

      continue;
    }

    else if (strcmp(argv[0], "status") == 0)
    {
      if (argc == 1)
      {
        printf("Instance name not specified\n");
        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      inst_status(argv[1], inst_path);
      continue;
    }
    
    else if (strcmp(argv[0], "list") == 0)
    {
      list_insts();
      continue;
    }

    else if (strcmp(argv[0], "update") == 0)
    {
      if (argc == 1)
      {
        printf("Instance name not specified\n");
        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      update_inst(argv[1], inst_path);
      continue;
    }

    else if (strcmp(argv[0], "config") == 0)
    {
      if (argc <= 2)
      {
        printf("Instance name not specified\n");
        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      edit_conf(argv[1], inst_path, argv[2], argc > 3 ? argv[3] : NULL, argc > 4 ? argv[4] : NULL);
      continue;
    }

    else if (strcmp(argv[0], "info") == 0)
    {
      if (argc == 1)
      {
        printf("Instance not specified\n");
        continue;
      }

      if (stat(inst_path, &st) != 0)
      {
        printf("Instance '%s' does not exist\n", argv[1]);
        continue;
      }

      inst_conf cfg = {0};

      inst_conf_file(argv[1], inst_path, &cfg);

      printf("\n");
      printf
      (
        "Instance '%s' info:\n\n"

        "  Edition: %s\n"
        "  Version: %s\n",
        argv[1], cfg.edit, cfg.ver
      );

      if (strcmp(cfg.edit, "java") == 0 || strcmp(cfg.edit, "Java") == 0)
      {
        if (cfg.mod[0] != '\0' && strcmp(cfg.mod, "vanilla") != 0 || strcmp(cfg.mod, "Vanilla") != 0)
        {
          printf
          (
            "  Mod loader: %s\n"
            "  Loader version: %s\n"
            "  Loader Installer: %s\n",
            cfg.mod, cfg.mod_vers, cfg.mod_installer
          );
        }

        printf
        (
          "  Minimum ram: %s\n"
          "  Maximum ram: %s\n"
          "  Java path: %s\n"
          "  cli: %s\n",
          cfg.min, cfg.max, cfg.jva_vrs, cfg.nogui
        );
      }

      else if (strcmp(cfg.edit, "bedrock") == 0 || strcmp(cfg.edit, "Bedrock") == 0)
      {
        printf("  Specific version: %s\n", cfg.bds_vers);
      }

      printf("  Exec: %s\n", cfg.exec);

      printf("\n");

      continue;
    }


    else
    {
      printf("Unknown directive '%s'\n", argv[0]);
      continue;
    }
  }
}