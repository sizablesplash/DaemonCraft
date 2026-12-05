#include "../daemoncraft.h"

/*

char conf_file[1024];
char dmncrf_root[1024];
char logs[1024];
char instncs_root[1024];

*/

int main(int argc, char *argv[])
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

    else if (strcmp(argv[1], "-s") == 0)
    {
      if (argc == 3 && strcmp(argv[2], "-h") == 0)
      {
        printf("Currently no sub-commands for this. Maybe eventually\n");
        return 0;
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
            
            "  --create\n"
            "  --delete\n"
            "  --start\n"
            "  --stop\n"
          );
        }

        if (strcmp(argv[2], "--create") == 0)
        {
          if (argc < 4)
          {
            printf("Please enter an instance name\n");
            return -1;
          }

          else if (strcmp(argv[3], "-h") == 0)
          {
            printf(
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
          }

          char inst_path[1024];
          snprintf(inst_path, sizeof(inst_path), "%s/%s", INSTNCES, argv[3]);
          struct stat st;
          
          if (stat(inst_path, &st) == 0)
          {
            printf("Instance with the same name '%s' already exists\n", argv[3]);
            return -1;
          }

          if (argc > 4)
          {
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

              else if (argc == 10)
              {
                printf(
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
                sleep(5);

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
                printf(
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
                sleep(5);

                if (write_conf(inst_path, argv[3], argv[4], argv[5], argv[6], argv[7], argv[8], NULL, argc) != 0)
                {
                  printf("Failed to create instance '%s'\n", argv[3]);
                  return -1;
                }

                else printf("Created instance '%s'\n", argv[3]);
                return 0;
              }
            }

            else if (strcmp(argv[4], "bedrock") == 0 || strcmp(argv[4], "Bedrock") == 0)
            {
              printf("DaemonCraft does not have support for Bedrock edition yet\n");
              return 0;
              TODO: // add support
            }

            else
            {
              printf("'%s' not a valid edition. Java or Bedrock\n", argv[4]);
              return -1;
            }
          }

          else if (argc == 2)
          {
            cli();
          }

          else
          {
            printf("Placeholder error\n");
            return -1;
          }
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
                printf("Failed to delete instance\n");
                return -1;
              }

              else printf("Sucessfully deleted instance %s\n", argv[3]);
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
      }
    }

    else
    {
      printf("'%s' not a valid command. Please run 'sudo DaemonCraft -h' to see a list of commands.\n", argv[1]);
      return -1;
    }
  }

  else
  {
    printf(
     "Welcome to DaemonCraft! Thank you for using it.\n"
     "(C) Sizable Splash v%s\n"
      "Run 'sudo daemoncraft -h' to see a list of commands to use\n",
      DMNCRFT_VERS
    );
    return 0;
  }

  return 0;
}