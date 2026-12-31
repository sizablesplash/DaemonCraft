/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "2.5.7"

char
  listen_addr[128],
  fpm_path[1024];

int main(int argc, char *argv[])
{
  if (geteuid() != 0)
  {
    printf("%s requires sudo/root permissions\n", argv[0]);
    return -1;
  }

  if (main_conf_file() != 0) return -1;

  if
  (
    dmncrft_root[0] == '\0' ||
    instances[0] == '\0' ||
//    logs[0] == '\0' ||
    run_dir[0] == '\0' ||
    os_type[0] == '\0' ||
    jva_path[0] == '\0' ||
    jva_path_end[0] == '\0'
  )
  {
    printf("Missing config options:\n\n");

    if (dmncrft_root[0] == '\0') printf("  dmncrft_root\n");
    if (instances[0] == '\0') printf("  instances\n");
//    if (logs[0] == '\0') printf("  logs\n");
    if (run_dir[0] == '\0') printf("  run_dir\n");
    if (os_type[0] == '\0') printf("  os_type\n");
    if (jva_path[0] == '\0') printf("  jva_path\n");
    if (jva_path_end[0] == '\0') printf("  jva_path_end\n");

    printf("\n");

    return -1;
  }

  struct stat st;

  if (argc >= 2)
  {
    if (strcmp(argv[1], "-v") == 0)
    {
      printf(DMNCRFT_VERS);
      return 0;
    }

    if (strcmp(argv[1], "-h") == 0)
    {
      printf
      (
        "DaemonCraft help guide:\n\n"

        "  '-h'    Lists help guide\n"
        "  '-m'    The CLI manager and its sub-commands; add '-m -h' for help\n"
        "  '-s'    Intended for the Daemon system and web server; run '-s -h' for help\n"
        "  '-v'    Lists DaemonCraft version\n"

        "\nFor more detail, visit the README at the GitHub https://github.com/sizablesplash/DaemonCraft\n\n"
      );

      return 0;
    }

    else if (strcmp(argv[1], "-s") == 0)
    {
      if (argc >= 3 && strcmp(argv[2], "-h") == 0)
      {
        printf
        (
          "DaemonCraft web server helper:\n\n"

          "  '--mongoose'      Mongoose web server\n"
          "  '--mongoose -v'   Mongoose version\n"
          "  '--spyderfly'     SpyderFly web server\n"
          "  '--spyderfly -v'  SpyderFly version\n"

          "\n"
        );

        return 0;
      }

      if (argc < 3)
      {
        if (dmncrf_daemon() != 0) return -1;
      }

      if (argc >= 3)
      {
        if (strcmp(argv[2], "--mongoose") == 0)
        {
          if (argc >= 4 && strcmp(argv[3], "-v") == 0)
          {
            printf("Mongoose web server version: '%s'\n", MG_VERSION);
            return 0;
          }

          if (argc < 5)
          {
            if (argc == 3) printf("Needs PHP sock & listen address specified\n");
            else if (argc == 4) printf("PHP sock: %s' missing listen address\n", argv[3]);

            else printf("Placeholder\n");

            return -1;
          }

          snprintf(fpm_path, sizeof(fpm_path), argv[3]);
          snprintf(listen_addr, sizeof(listen_addr), argv[4]);

          if (mongoose() != 0) return -1;

          else return 0;
        }

        else if (strcmp(argv[2], "--spyderfly") == 0)
        {
          if (argc >= 4 && strcmp(argv[3], "-v") == 0)
          {
            printf("SpyderFly web server version: '%s'\n", SPYDRFLY_VERSION);
            return 0;
          }

          if (spydrfly() != 0) return -1;

          else return 0;
        }

        else
        {
          printf("Unkown directive: '%s'\n", argv[2]);
          return -1;
        }
      }

      return 0;
    }

    else if (strcmp(argv[1], "-m") == 0)
    {
      if (argc == 2)
      {
        cli();
        return 0;
      }

      else if (argc >= 3)
      {
        char inst_path[1024];

        if (argc >= 4) snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, argv[3]);

        if (argc == 3 && strcmp(argv[2], "-h") == 0)
        {
          printf
          (
            "DaemonCraft CLI manager helper:\n\n"

            "  '-h'                Lists this helper\n"
            "  '-t'                Tests all configs; add instance name at the end to test a specific config\n"
            "  '-T'                Lists config details with test; add instance name at the end to test a specific config\n"

            "\n"

            "  '--list'                 Lists instances and their status\n"
            "  '--start [inst_name]'    Starts an instance\n"
            "  '--stop [inst_name]'     Stops an active instance\n"
            "  '--resume [inst_name]'   Allows you to resume the active console of an instance\n"
            "  '--status [inst_name]'   Shows status of an instance with PID and port number\n"
            "  '--create [inst_name]'   Walks you through creating an instance. Run '--create -h' for help\n"
            "  '--delete [inst_name]'   Deletes an instance\n"
            "  '--update [inst_name]'   Updates an instance\n"
            "  '--config [inst_name]'   Easily change a config option with an instance\n"
            "  '--info [inst_name]'     Lists instance DaemonCraft information\n"

            "\nFor more detail, visit the README at the GitHub https://github.com/sizablesplash/DaemonCraft\n\n"
          );
        }

        else if (strcmp(argv[2], "-t") == 0)
        {
          if (argc <= 3)
          {
            test_all_conf(argv[2]);
            return 0;
          }

          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, argv[3]);

          struct stat st;
          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          inst_conf cfg = {0};
          if (inst_conf_file(argv[3], inst_path, &cfg) != 0) return -1;
          else return 0;
        }

        else if (strcmp(argv[2], "-T") == 0)
        {
          if (argc <= 3)
          {
            test_all_conf(argv[2]);
            return 0;
          }

          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, argv[3]);

          struct stat st;
          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          inst_conf cfg = {0};
          if (inst_conf_file(argv[3], inst_path, &cfg) != 0) return -1;

          list_conf(&cfg);

          return 0;
        }

        else if (strcmp(argv[2], "--create") == 0)
        {
          if (argc <= 3)
          {
            printf("Instance name must be specified. Run 'sudo %s %s %s -h' to see help\n", argv[0], argv[1], argv[2]);
            return -1;
          }

          else if (strcmp(argv[3], "-h") == 0)
          {
            printf
            (
              "DaemonCraft instance creator helper:\n\n"

              "  Creating a Java instance: 'sudo %s %s %s [instance name] java [version number] [mod loader (or 'vanilla' for a vanilla server)] [minimum ram (MB)] [maximum ram (MB)]'\n"
              
              "\n"
              
              "  Creating a Bedrock instance: 'sudo %s %s %s [instance name] bedrock [put 'latest' or 'preview' depending on what you want]'\n"
              
              "\n"

              "Add '-y' at the end of each if you want it to start after creation\n",
              argv[0], argv[1], argv[2],
              argv[0], argv[1], argv[2]
            );

            return 0;
            TODO: // Add modded server support
          }

          if (argc == 4)
          {
            if (stat(inst_path, &st) == 0)
            {
              printf("Instance '%s' already exists at '%s'\n", argv[3], inst_path);
              return -1;
            }

            if (crt_inst(argv[3], inst_path) != 0)
            {
              printf("Failed to create instance '%s'\n", argv[3]);
              return -1;
            }

            else printf("Sucessfully created instance '%s'\n", argv[3]);

            return 0;
          }

          else if (argc >= 5)
          {
            if (stat(inst_path, &st) == 0)
            {
              printf("Instance '%s' already exists at '%s'\n", argv[3], inst_path);
              return -1;
            }

            if (strcmp(argv[4], "java") == 0 || strcmp(argv[4], "Java") == 0)
            {
              if (argc < 9)
              {
                printf
                (
                  "Missing or invalid directives\n"
                  "Example command: 'sudo %s %s %s %s %s %s vanilla 2000 4000'\n",
                  argv[0], argv[1], argv[2], argv[3], argv[4],
                  LATEST_JVA_VERS
                );

                return -1;
              }
              
              if (argc <= 9 && strcmp(argv[6], "vanilla") != 0 && strcmp(argv[6], "Vanilla") != 0)
              {
                printf("Mod loader: '%s' Needs loader version & installer version\n", argv[6]);
//                return -1;
              }

              else if (argc >= 11 && strcmp(argv[6], "vanilla") != 0 && strcmp(argv[6], "Vanilla") != 0)
              {
                /*
                if (argc >= 12 && strcmp(argv[11], "-y") == 0)
                {
                  if (write_conf(inst_path, argv[3], "java", argv[5], argv[6], argv[7], argv[8], argv[9], argc) != 0)
                  {
                    printf("Failed to create instance '%s'\n", argv[3]);
                    return -1;
                  }

                  else printf("Sucessfully created instance '%s'\n", argv[3]);

                  return 0;
                }
                */
              }

              if (argc >= 10 && strcmp(argv[9], "-y") == 0)
              {
                if (write_conf(inst_path, argv[3], "java", argv[5], argv[6], argv[7], argv[8], argv[9], argc) != 0)
                {
                  printf("Failed to create instance '%s'\n", argv[3]);
                  return -1;
                }

                else printf("Sucessfully created instance '%s'\n", argv[3]);

                return 0;
              }

              if (strcmp(argv[6], "vanilla") == 0 || strcmp(argv[6], "Vanilla") == 0)
              {
                printf
                (
                  "Config read:\n\n"

                  "  Name: '%s'\n"
                  "  Edition: 'java'\n"
                  "  Version: '%s'\n"
                  "  mod loader: '%s'\n"
                  "  Minimum ram: '%s'\n"
                  "  Maximum ram: '%s'\n",
                  argv[3], argv[5], argv[6], argv[7], argv[8]
                );
              }

              else
              {
                printf
                (
                  "Config read:\n\n"

                  "  Name: '%s'\n"
                  "  Edition: 'java'\n"
                  "  Version: '%s'\n"
                  "  mod loader: '%s'\n"
                  "  loader version: ''\n"
                  "  loader installer: ''\n"
                  "  Minimum ram: '%s'\n"
                  "  Maximum ram: '%s'\n",
                  argv[3], argv[5], argv[6], argv[7], argv[8]
                );
              }

              printf("\nPress enter if this looks correct or enter 'q' to exit: ");
              char c[10];
              fgets(c, sizeof(c), stdin);
              c[strcspn(c, "\r\n")] = '\0';

              if (strcmp(c, "q") == 0 || strcmp(c, "Q") == 0 || strcmp(c, "quit") == 0 || strcmp(c, "Quit") == 0)
              {
                printf("Not creating instance, exiting now...\n");
                return 0;
              }

              if (write_conf(inst_path, argv[3], "java", argv[5], argv[6], argv[7], argv[8], NULL, argc) != 0)
              {
                printf("Failed to create instance '%s'\n", argv[3]);
                return -1;
              }

              else printf("Sucessfully created instance '%s'\n", argv[3]);

              return 0;
            }

            else if (strcmp(argv[4], "bedrock") == 0 || strcmp(argv[4], "Bedrock") == 0)
            {
              if (argc < 6)
              {
                printf
                (
                  "Missing or invalid directives\n"
                  "Example command: 'sudo %s %s %s %s %s latest'\n",
                  argv[0], argv[1], argv[2], argv[3], argv[4]
                );

                return -1;
              }

              if (argc >= 7 && strcmp(argv[6], "-y") == 0)
              {
                if (write_conf(inst_path, argv[3], "bedrock", argv[5], NULL, NULL, NULL, argv[6], argc) != 0)
                {
                  printf("Failed to create instance '%s'\n", argv[3]);
                  return -1;
                }

                else printf("Sucessfully created instance '%s'\n", argv[3]);

                return 0;
              }

              printf
              (
                "Config read:\n\n"

                "  Name: '%s'\n"
                "  Edition: 'bedrock'\n"
                "  Version: '%s'\n"
                "\nPress enter if this looks correct or enter 'q' to exit: ",
                argv[3], argv[5]
              );

              char c[10];
              fgets(c, sizeof(c), stdin);
              c[strcspn(c, "\r\n")] = '\0';

              if (strcmp(c, "q") == 0 || strcmp(c, "Q") == 0 || strcmp(c, "quit") == 0 || strcmp(c, "Quit") == 0)
              {
                printf("Not creating instance, exiting now...\n");
                return 0;
              }

              if (write_conf(inst_path, argv[3], "bedrock", argv[5], NULL, NULL, NULL, NULL, argc) != 0)
              {
                printf("Failed to create instance '%s'\n", argv[3]);
                return -1;
              }

              else printf("Sucessfully created instance '%s'\n", argv[3]);

              return 0;
            }

            else
            {
              printf("Error! Unknown edition: '%s'\n", argv[4]);
              return -1;
            }

            return 0;
          }

          return 0;
        }

        else if (strcmp(argv[2], "--delete") == 0)
        {
          if (argc <= 3)
          {
            printf("Instance name not specified\n");
            return -1;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (strcmp(argv[3], "DaemonDeck") == 0)
          {
            printf("WARNING!!!! Are you sure you want to delete DaemonDeck? y/n: ");
            char c[10];
            fgets(c, sizeof(c), stdin);
            c[strcspn(c, "\r\n")] = '\0';

            if (strcmp(c, "n") == 0 || strcmp(c, "n") == 0 || strcmp(c, "No") == 0 || strcmp(c, "NO") == 0)
            {
              printf("Not deleting %s...\n", argv[3]);
              return 0;
            }

            if (rm_inst(argv[3], inst_path) != 0)
            {
              printf("Failed to delete instance '%s'\n", argv[3]);
              return -1;
            }

            else printf("Sucessfully deleted instance '%s'\n", argv[3]);

            return 0;
          }

          if (argc >= 5 && strcmp(argv[4], "-y") == 0)
          {
            if (rm_inst(argv[3], inst_path) != 0)
            {
              printf("Failed to delete instance '%s'\n", argv[3]);
              return -1;
            }

            else printf("Sucessfully deleted instance '%s'\n", argv[3]);

            return 0;
          }

          printf("Are you sure you want to delete instance '%s'? y/n: ", argv[3]);
          char c[10];
          fgets(c, sizeof(c), stdin);
          c[strcspn(c, "\r\n")] = '\0';

          if (strcmp(c, "y") == 0 || strcmp(c, "Y") == 0 || strcmp(c, "yes") == 0 || strcmp(c, "Yes") == 0)
          {
            if (rm_inst(argv[3], inst_path) != 0)
            {
              printf("Failed to delete instance '%s'\n", argv[3]);
              return -1;
            }

            else printf("Sucessfully deleted instance '%s'\n", argv[3]);

            return 0;
          }

          else printf("Not deleting instance '%s'...\n", argv[3]);

          return 0;
        }

        else if (strcmp(argv[2], "--start") == 0)
        {
          if (argc <= 3)
          {
            printf("Instance name not specified\n");
            return -1;
          }

          if (strcmp(argv[3], "--all") == 0)
          {
            printf("Starting all instances...\n");

            start_all();

            return 0;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          inst_conf cfg = {0};

          if (inst_conf_file(argv[3], inst_path, &cfg) != 0) return -1;

          if (argc >= 5)
          {
            if (strt_inst(argv[3], inst_path, &cfg, argv[4]) < 0) return -1;
          }

          else
          {
            if (strt_inst(argv[3], inst_path, &cfg, "placeholder") < 0) return -1;
          }

          return 0;
        }

        else if (strcmp(argv[2], "--stop") == 0)
        {
          if (argc <= 3)
          {
            printf("Instance name not specified\n");
            return -1;
          }

          if (strcmp(argv[3], "--all") == 0)
          {
            printf("Stopping all instances...\n");

            stop_all();

            return 0;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (stop_inst(argv[3], inst_path) != 0) return -1;

          else return 0;
        }

        else if (strcmp(argv[2], "--resume") == 0)
        {
          if (argc <= 3)
          {
            printf("Instance name is not specified\n");
            return -1;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (resume_inst(argv[3], inst_path) != 0) return -1;

          else return 0;
        }

        else if (strcmp(argv[2], "--status") == 0)
        {
          if (argc == 3)
          {
            printf("Instance name not specified\n");
            return -1;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (inst_status(argv[3], inst_path) != 0) return -1;

          else return 0;
        }

        else if (strcmp(argv[2], "--list") == 0)
        {
          list_insts();
          return 0;
        }

        else if (strcmp(argv[2], "--update") == 0)
        {
          if (argc == 3)
          {
            printf("Instance name not specified\n");
            return -1;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (update_inst(argv[3], inst_path) != 0) return -1;

          else return 0;
        }

        else if (strcmp(argv[2], "--config") == 0)
        {
          if (argc <= 3)
          {
            printf("Instance name not specified\n");
            return -1;
          }
          
          else if (strcmp(argv[3], "-h") == 0)
          {
            printf
            (
              "\nDaemonCraft config manager:\n\n"

              "  '--list [setting]'    List what a current value of a setting is\n"
              "  '--edit [seting]'     Edit a specific config type\n"

              "\n"
            );

            return 0;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          else if (argc == 4)
          {
            printf("Missing option\n");
            printf("Example: 'sudo %s %s %s %s --list port'\n", argv[0], argv[1], argv[2], argv[3]);
            return -1;
          }

          else if (argc == 5)
          {
            printf("Missing value\n");
            printf("Example: 'sudo %s %s %s %s %s port'\n", argv[0], argv[1], argv[2], argv[3], argv[4]);
            return -1;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (edit_conf(argv[3], inst_path, argv[4], argc > 5 ? argv[5] : NULL, argc > 6 ? argv[6] : NULL) != 0) return -1;

//          if (edit_conf(argv[3], inst_path, argv[4], argv[5]) != 0) return -1;

          else return 0;
        }

        else if (strcmp(argv[2], "--info") == 0)
        {
          if (argc <= 3)
          {
            printf("Instance not specified\n");
            return -1;
          }

          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          inst_conf cfg = {0};

          inst_conf_file(argv[3], inst_path, &cfg);

          printf("\n");
          printf
          (
            "Instance '%s' info:\n\n"

            "  Edition: %s\n"
            "  Version: %s\n",
            argv[3], cfg.edit, cfg.ver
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

          return 0;
        }

        else
        {
          printf("Unknown directive '%s'\n", argv[2]);
          return -1;
        }
      }
    }

    else
    {
      printf("Unknown directive: '%s'\n", argv[1]);
      return -1;
    }
  }

  else
  {
    printf
    (
      "Welcome to DaemonCraft!\n"
      "Copyright (C) Sizable Splash\n"
      "Version: '%s' built for %s\n"
      "Run 'sudo daemoncraft -h' to see sub-commands\n",
      DMNCRFT_VERS, os_type
    );

    return 0;
  }

  return 0;
}