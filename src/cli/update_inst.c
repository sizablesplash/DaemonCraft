#include "../daemoncraft.h"

#define FILE_VERS "1.0"

int update_inst(const char *inst_name, const char *inst_path)
{
  char check_vers[128];
  inst_conf cfg = {0};

  inst_conf_file(inst_name, inst_path, &cfg);

  if (strcmp(cfg.edit, "java") == 0 || strcmp(cfg.edit, "Java") == 0)
  {
    printf("Nothing currently setup for Java\n");
    return 0;
  }

  else if (strcmp(cfg.edit, "bedrock") == 0 || strcmp(cfg.edit, "Bedrock") == 0)
  {
    bds_vers_check(check_vers, sizeof(check_vers), &cfg);

    if (check_vers[0] == '\0')
    {
      printf("Failed to check latest version\n");
      return -1;
    }

    if (strcmp(cfg.bds_vers, check_vers) < 0)
    {
      printf
      (
        "WARNING: Server needs to be updated\n\n"

        "Current server version: '%s'\n"
        "Latest BDS version: '%s'\n",
        cfg.ver, check_vers
      );

      return 0;
    }

    else if (strcmp(cfg.bds_vers, check_vers) > 0)
    {
      printf
      (
        "WARNING: Current BDS version is newer than latest BDS version:\n\n"

        "Current BDS version: '%s'\n"
        "Latest BDS version: '%s'\n",
        cfg.bds_vers, check_vers
      );

      return 0;
    }

    else if (strcmp(cfg.bds_vers, check_vers) == 0)
    {
      printf("Current version is latest version. No need to update.\n");
      return 0;
    }

    printf("Not setup yet\n");
    
    TODO: // addd the update feature
  }

  else
  {
    printf("Unknown edition: '%s'\n", cfg.edit);
    return -1;
  }

  return 0;
}