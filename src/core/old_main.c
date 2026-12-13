/*
 * Copyright (C) SizableSplash 2026
 */

 // Unused old main file, keeping it because I don't want to delete it

#include "../daemoncraft.h"

//int main(int argc, char *argv[])
int placeholder(int argc, char *argv[])
{
  if (geteuid() != 0)
  {
    printf("DaemonCraft requires sudo\n");
    return 0;
  }

  if (argc >= 2)
  {
    if (strcmp(argv[1], "-h") == 0)
    {
      printf("DaemonCraft commands:\n"
        "  -h    lists sub-commands\n"
        "  -s    for the daemon system\n"
        "  -m    CLI server mannager\n"
        "\n"
        "Each sub-command also has a -h option, so you can check. Example: 'sudo daemoncraft -m -h'\n"
      );
    }

    else if (strcmp(argv[1], "-v") == 0)
    {
      printf(DMNCRFT_VERS);
    }

    else if (strcmp(argv[1], "-s") == 0)
    {
      if (argc == 3)
      {
        if (strcmp(argv[2], "-h") == 0)
        {
          printf("Currently no sub-commands for this. Maybe eventually\n");
          return 0;
        }

        else if (strcmp(argv[2], "--daemon") == 0)
        {
          TODO: // add this
        }

        else if (strcmp(argv[2], "--web") == 0)
        {
          printf("Starting SpyderFly...\n");
          
          if (spydrfly() != 0)
          {
            printf("Failed to start SpyderFly\n");
            return -1;
          }
          
          else return 0;
        }

        else if (argc == 4)
        {
          if
          (
            strcmp(argv[2], "--web") && strcmp(argv[3], "--daemon") == 0 ||
            strcmp(argv[2], "--daemon") && strcmp(argv[3], "--web") == 0
          )
          {
            // add the daemon

            printf("Starting SpyderFly...\n");
            
            if (spydrfly() != 0)
            {
              printf("Failed to start SpyderFly\n");
              return -1;
            }

            else return 0;
          }
        }

        else printf("Unkown sub-command: '%s'\n", argv[2]);
      }
      
      printf("Starting SpyderFly...\n");
      
      if (spydrfly() != 0)
      {
        printf("Failed to start SpyderFly\n");
        return -1;
      }

      else return 0;
    }

    else if (strcmp(argv[1], "-m") == 0)
    {
      if (argc == 2)
      {
        cli();
      }

      if (argc >= 3)
      {
        if (strcmp(argv[2], "-h") == 0)
        {
          printf(
            "DaemonCraft -m helper:\n\n"
            
            "  --list\n"
            "  --create\n"
            "  --delete\n"
            "  --start\n"
            "  --stop\n"
            "  --resume\n"
            "\n"
          );
        }

        else if (strcmp(argv[2], "--list") == 0)
        {
          if (list_insts() != 0) return -1;

          else return 0;
          TODO2: // doesn't work
        }

        else if (strcmp(argv[2], "--create") == 0)
        {
          if (argc < 4)
          {
            printf("Please enter an instance name\nRun 'sudo daemoncraft -m -h' for help\n");
            return -1;
          }

          else if (strcmp(argv[3], "-h") == 0)
          {
            printf
            (
              "Creating an instance helper:\n\n"

              " --create [name]\n"
              "  Runs you through the standard CLI instance creator\n"
              " --create [name] bedrock [version]\n"
              "   Creates a bedrock instance. Specify 'latest' or 'preview'.\n"
              " --create [name] java [version] [mod] [min] [max]\n"
              "   Creates a Java instance\n"
              "\n"
              "After all your parameters have been set, you can add '-y' at the end as a way to automatically accept any prompts\n"
            );

            return 0;
          }

          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, argv[3]);
          struct stat st;
          
          if (stat(inst_path, &st) == 0)
          {
            printf("Instance with the same name '%s' already exists\n", argv[3]);
            return -1;
          }

          if (argc >= 4)
          {
            if (argc == 4)
            {
              if (crt_inst(argv[3], inst_path) != 0)
              {
                printf("Failed to create instance '%s'\n", argv[3]);
                return -1;
              }

              else
              {
                printf("Instance '%s' sucessfully created\n", argv[3]);
                return 0;
              }
            }

            if (strcmp(argv[4], "java") == 0 || strcmp(argv[4], "Java") == 0)
            {
              if (argc < 9)
              {
                printf(
                  "Missing important info. Example command:\n"
                  "'sudo daemoncraft -m --create example java 26.3 vanilla 2000 4000'\n"
                );
                return -1;
              }

              printf
              (
                "\nConfig:\n\n"
                "Path: '%s'\n"
                "Name: '%s'\n"
                "Edition: '%s'\n"
                "Version: '%s'\n"
                "Mod loader: '%s'\n"
                "Min ram: '%s'\n"
                "Max ram: '%s'\n",

                inst_path, argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]
              );

              sleep(1);

              if (argc == 10)
              {
                if (strcmp(argv[4], "vanilla") != 0 || strcmp(argv[4], "Vanilla") != 0)
                {
                  printf("Mod loader: '%s' needs loader & installer version specified\n", argv[4]);
                  return -1;
                }

                if (write_conf(inst_path, argv[3], argv[4], argv[5], argv[6], argv[7], argv[8], argv[9], argc) != 0)
                {
                  printf("Failed to create instance '%s'\n", argv[3]);
                  return -1;
                }

                else printf("Created instance '%s'\n", argv[3]);
                return 0;
              }

              else if (argc == 9)
              {
                if (write_conf(inst_path, argv[3], argv[4], argv[5], argv[6], argv[7], argv[8], NULL, argc) != 0)
                {
                  printf("Failed to create instance '%s'\n", argv[3]);
                  return -1;
                }

                else printf("Created instance '%s'\n", argv[3]);

                return 0;
              }

              else
              {
                printf("Idk, sum error\n");
                return -1;
              }
            }

            else if (strcmp(argv[4], "bedrock") == 0 || strcmp(argv[4], "Bedrock") == 0)
            {
              if (argc == 6)
              {
                printf
                (
                  "\nConfig:\n\n"
                  "Path: '%s'\n"
                  "Name: '%s'\n"
                  "Edition: '%s'\n"
                  "Version: '%s'\n"
                  "Mod loader: '%s'\n"
                  "Min ram: '%s'\n"
                  "Max ram: '%s'\n", 
                  inst_path, argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]
                );

                sleep(1);

                if (write_conf(inst_path, argv[3], argv[4], argv[5], NULL, NULL, NULL, NULL, argc) != 0)
                {
                  printf("Failed to create instance '%s'\n", argv[3]);
                  return -1;
                }

                else printf("Sucessfully created instance '%s'\n", argv[3]);
              }

              else if (argc == 7)
              {
                if (write_conf(inst_path, argv[3], argv[4], argv[5], NULL, NULL, NULL, argv[6], argc) != 0)
                {
                  printf("Failed to create instance '%s'\n", argv[3]);
                  return -1;
                }

                else printf("Sucessfully created instance '%s'\n", argv[3]);
              }
              
              else
              {
                printf("Idk, sum error\n");
                return -1;
              }

              return 0;
            }

            else
            {
              printf("'%s' not a valid edition. Java or Bedrock\n", argv[4]);
              return -1;
            }
          }

          else cli();
        }



        else if (strcmp(argv[2], "--delete") == 0)
        {
          if (argc < 3)
          {
            printf("Instance name not specified\n");
            return -1;
          }

          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, argv[3]);
          struct stat st;
          
          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (argc >= 5)
          {
            if (strcmp(argv[4], "-y") == 0)
            {
              if (rm_inst(inst_path) != 0)
              {
                printf("Failed to delete instance '%s'\n", argv[3]);
                return -1;
              }

              else printf("Sucessfully deleted instance '%s'\n", argv[3]);

              return 0;
            }
          }

          else
          {
            char del;
            printf("Are you sure you want to delete instance '%s'? y/n: ", argv[3]);
            scanf("%c", &del);
            
            if (del == 'y' || del == 'Y')
            {
              printf("Deleting instance '%s'...\n", argv[3]);

              if (rm_inst(inst_path) != 0)
              {
                printf("Failed to delete instance '%s'\n", argv[3]);
                return -1;
              }

              else printf("Sucessfully deleted instance '%s'\n", argv[3]);
              return 0;
            }
          }
        }

        else if (strcmp(argv[2], "--start") == 0)
        {
          if (argc < 4)
          {
            printf("Instance name not specified\n");
            return -1;
          }

          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, argv[3]);
          struct stat st;
          
          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (argc >= 4)
          {
            inst_conf cfg = {0};
            if (inst_conf_file(argv[3], inst_path, &cfg) != 0)
            {
              printf("Failed to start instance '%s'\n", argv[3]);
              return -1;
            }

            else printf("Sucessfully started instance '%s'\n", argv[3]);

            return 0;
          }

/*
          if (strcmp(argv[4], "java") == 0 || strcmp(argv[4], "Java") == 0)
          {
            if (argc >= 9)
            {
              if (strt_inst(argv[3], inst_path, argv[4], argv[5], argv[6], argv[7], argv[8]) < 0)
              {
                printf("Failed to start instance '%s'\n", argv[3]);
                printf(
                  "Troubleshooting tip: a command should look like this:"
                  "'sudo daemoncraft -m --start example java 26.3 vanilla 2000M 4000M'\n"
                );
                return -1;
              }

              else printf("Successfully started instance '%s'\n", argv[3]);
              return 0;
            }

            if (inst_conf_file(argv[3], inst_path) != 0)
            {
              printf("Failed to start instance '%s'\n", argv[3]);
              return -1;
            }
          }
          
          else if (strcmp(argv[4], "bedrock") == 0 || strcmp(argv[4], "Bedrock") == 0)
          {
            if (argc >= 6)
            {
              if (strt_inst(argv[3], inst_path, argv[4], argv[5], NULL, NULL, NULL) < 0)
              {
                printf("Failed to start instance '%s'\n", argv[3]);
                printf
                (
                  "Troubleshooting tip: a command should look like this:"
                  "'sudo daemoncraft -m --start example bedrock latest'\n"
                );

                return -1;
              }

              else printf("Successfully started instance '%s'\n", argv[3]);
              return 0;
            }

            if (inst_conf_file(argv[3], inst_path) != 0)
            {
              printf("Failed to start instance '%s'\n", argv[3]);
              return -1;
            }
          }

          else
          {
            if (inst_conf_file(argv[3], inst_path) != 0)
            {
              printf("Failed to start instance '%s'\n", argv[3]);
              return -1;
            }

            else printf("Sucessfully started instance '%s'\n", argv[3]);

            return 0;
          }
*/
        }

        else if (strcmp(argv[2], "--stop") == 0)
        {
          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, argv[3]);
          struct stat st;
          
          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (stop_inst(argv[3], inst_path) != 0)
          {
            printf("Instance '%s' is not running\n", argv[3]);
            return -1;
          }

          else printf("Sucessfully stopped instance '%s'\n", argv[3]);

          return 0;
        }

        else if (strcmp(argv[2], "--resume") == 0)
        {
          if (argc < 4)
          {
            printf("Instance name must be specified\n");
            return -1;
          }

          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, argv[3]);
          struct stat st;
          
          if (stat(inst_path, &st) != 0)
          {
            printf("Instance '%s' does not exist\n", argv[3]);
            return -1;
          }

          if (resume_inst(argv[3], inst_path) != 0)
          {
            printf("Failed to resume instance terminal\n");
            return -1;
          }

          else return 0;
        }

        else
        {
          printf("Unkown command: '%s'\n", argv[2]);
          return -1;
        }
      }
    }

    else
    {
      printf("\n'%s' not a valid command. Please run 'sudo DaemonCraft -h' to see a list of commands.\n\n", argv[1]);
      return -1;
    }
  }

  else
  {
    printf("\n"
     "Welcome to DaemonCraft! Thank you for using it.\n"
     "(C) Sizable Splash v%s\n"
     
      "\nRun 'sudo daemoncraft -h' to see a list of commands to use\n\n",
      DMNCRFT_VERS
    );
    
    return 0;
  }

  return 0;
}