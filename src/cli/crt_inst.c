/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.3.1"

typedef struct
{
  int major;
  int minor;
  int patch;

} semver3_t;

static int parse_ver3(const char *s, semver3_t *out)
{
  if (!s || !out) return -1;

  out->major = 0;
  out->minor = 0;
  out->patch = 0;
  int n = sscanf(s, "%d.%d.%d", &out->major, &out->minor, &out->patch);

  return (n >= 2) ? 0 : -1;
}

static int cmp_ver3(const semver3_t *a, const semver3_t *b)
{
  if (a->major != b->major) return (a->major > b->major) ? 1 : -1;

  if (a->minor != b->minor) return (a->minor > b->minor) ? 1 : -1;

  if (a->patch != b->patch) return (a->patch > b->patch) ? 1 : -1;

  return 0;
}

void jdk_vers_find(const char *version, char *java_vers, size_t cap)
{
  semver3_t v, v25, v21, v17;

  if 
  (
    parse_ver3(version, &v) == 0 &&
    parse_ver3("26.1", &v25) == 0 &&
    parse_ver3("1.20.5", &v21) == 0 &&
    parse_ver3("1.17", &v17) == 0
  )
  {
    if (cmp_ver3(&v, &v25) >= 0)
    {
      snprintf(java_vers, cap, "25");
      return;
    }

    if (cmp_ver3(&v, &v21) >= 0)
    {
      snprintf(java_vers, cap, "21");
      return;
    }

    if (cmp_ver3(&v, &v17) >= 0)
    {
      snprintf(java_vers, cap, "17");
      return;
    }

    snprintf(java_vers, cap, "8");
    return;
  }

  else snprintf(java_vers, cap, "25");
}

int write_conf
(
  const char *inst_root,
  const char *inst_name,
  const char *edition,
  char *version,
  char *mod,
  char *min,
  char *max,
  const char *bypass,
  int argc
)
{
  wrte_log("Creating %s...\n\n", inst_name);

  if (mkdir(inst_root, 0775) != 0)
  {
    wrte_log("Failed to create folder for %s\n", inst_name);
    perror(inst_root);
    return -1;
  }

  else wrte_log("[*] Created instance folder\n");

  char inst_conf_path[1024];
  snprintf(inst_conf_path, sizeof(inst_conf_path), "%s/%s.conf", inst_root, inst_name);

  char *exec;
  char xms[512], xmx[512];
  char java_vers[64];

  jdk_vers_find(version, java_vers, sizeof(java_vers));

  char jdk_path[1024];
  snprintf(jdk_path, sizeof(jdk_path), "%s/%s/%s", jva_path, java_vers, jva_path_end);

  if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0)
  {
    if (dwnld_server(inst_name, inst_root, edition, version, mod, NULL, sizeof(NULL)) != 0)
    {
      wrte_log("[*] Failed to download server\n");
      return -1;
    }

    else wrte_log("[*] Downloaded server\n");

    FILE *fp = fopen(inst_conf_path, "w");

    if (fp == NULL)
    {
      printf("Failed to create config file\n");
      return -1;
    }

    snprintf(xms, sizeof(xms), "-Xms%sM", min);
    snprintf(xmx, sizeof(xmx), "-Xmx%sM", max);
    exec = "server.jar";

    if (strcmp(mod, "vanilla") == 0 || strcmp(mod, "Vanilla") == 0)
    {
      fprintf(fp,

        "server\n"
        "{\n"
        "  name %s;\n"
        "  edition %s;\n"
        "  version %s;\n"

        "\n"

        "  startup\n"
        "  {\n"
        "    min_ram %s;\n"
        "    max_ram %s;\n"
        "    exec %s;\n"
        "    jdk_vers \"%s\";\n"
        "    cli nogui;\n"
        "  }\n"
        "}\n",

        inst_name, edition, version, xms, xmx, exec, jdk_path
      );
    }

    else
    {
      TODO: // remove these
      char *mod_vers = "NULL";
      char *mod_install = "NULL";

      fprintf(fp,

        "server\n"
        "{\n"
        "  name %s;\n"
        "  edition %s;\n"
        "  version %s;\n"

        "\n"

        "  mod\n"
        "  {\n"
        "    mod_loader %s;\n"
        "    loader_version %s;\n"
        "    loader_installer %s;\n"
        "  }\n"

        "\n"

        "  startup\n"
        "  {\n"
        "    min_ram %s;\n"
        "    max_ram %s;\n"
        "    exec %s;\n"
        "    jdk_vers \"%s\";\n"
        "    cli nogui;\n"
        "  }\n"
        "}\n",

        inst_name, edition, version, mod,
        mod_vers, mod_install,
        xms, xmx,
        exec, jdk_path
      );
    }

    fclose(fp);

    wrte_log("[*] Created config file\n");
  }

  else if (strcmp(edition, "bedrock") == 0 || strcmp(edition, "Bedrock") == 0)
  {
    exec = "./bedrock_server";
    mod = NULL;
    char bds_vers[128] = {0};

    if (dwnld_server(inst_name, inst_root, edition, version, mod, bds_vers, sizeof(bds_vers)) != 0)
    {
      wrte_log("[*] Failed to download server\n");
      return -1;
    }

    else wrte_log("[*] Downloaded server\n");    

    FILE *fp = fopen(inst_conf_path, "w");

    if (fp == NULL)
    {
      printf("Failed to create config file\n");
      return -1;
    }

    fprintf(fp,
      "server\n"
      "{\n"
      "  name %s;\n"
      "  edition %s;\n"
      "  version %s;\n"
      "  bds_vers %s;\n"

      "\n"

      "  startup\n"
      "  {\n"
      "    exec %s;\n"
      "  }\n"

      "\n"

      "}\n",
      inst_name, edition, version, bds_vers, exec
    );

    fclose(fp);
    wrte_log("[*] Created config\n");
  }

  char pptys[1024];
  snprintf(pptys, sizeof(pptys), "%s/server.properties", inst_root);

  write_pptys(inst_root, edition, pptys);

  inst_conf cfg = {0};

  if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0)
  {
    if (argc >= 10 && strcmp(bypass, "-y") == 0)
    {
      wrte_log("By entering the bypass, you automatically agree to the End User License Agreement from Microsoft\n");
      char eula[1024];
      snprintf(eula, sizeof(eula), "%s/eula.txt", inst_root);
      FILE *fp = fopen(eula, "w");
      
      if (!fp) wrte_log("Failed to create EULA\n");

      else
      {
        fprintf(fp, "eula=true\n");
        fclose(fp);
        wrte_log("Created EULA\n");
      }

      if (inst_conf_file(inst_name, inst_root, &cfg) != 0) return -1;

      if (strt_inst(inst_name, inst_root, &cfg, "-n") < 0)
      {
        wrte_log("Failed to start instance '%s'\n", inst_name);
        return -1;
      }

      else wrte_log("Sucessfully started instance '%s'\n", inst_name);

      return 0;
    }
  }

  else if (strcmp(edition, "bedrock") == 0 || strcmp(edition, "Bedrock") == 0)
  {
    if (argc >= 7 && strcmp(bypass, "-y") == 0)
    {
      wrte_log("Running bypass...\n");

      if (inst_conf_file(inst_name, inst_root, &cfg) != 0) return -1;

      if (strt_inst(inst_name, inst_root, &cfg, "-n") < 0)
      {
        wrte_log("Failed to start instance '%s'\n", inst_name);
        return -1;
      }

      else wrte_log("Sucessfully started instance '%s'\n", inst_name);

      return 0;
    }
  }

  printf("Would you like to start the instance? (y/n): ");
  char srt[10];
  fgets(srt, sizeof(srt), stdin);
  srt[strcspn(srt, "\r\n")] = '\0';

  if (strcmp(srt, "y") == 0 || strcmp(srt, "Y") == 0 || strcmp(srt, "yes") == 0 || strcmp(srt, "Yes") == 0)
  {

    printf("By pressing enter, you agree to the Microsoft End User License Agreement (EULA)."
      "If you do not wish to agree, please exit now by typing q or press enter to continue: "
    );

    char el[10];
    fgets(el, sizeof(el), stdin);
    el[strcspn(el, "\r\n")] = '\0';

    if (strcmp(el, "q") == 0 || strcmp(el, "Q") == 0 || strcmp(el, "quit") == 0 || strcmp(el, "Quit") == 0)
    {
      printf("EULA not signed, exiting now...\n");
      return 0;
    }

    else
    {
      if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0)
      {
        char eula[1024];
        snprintf(eula, sizeof(eula), "%s/eula.txt", inst_root);
        FILE *fp = fopen(eula, "w");

        if (!fp) printf("Failed to create EULA\n");

        else
        {
          fprintf(fp, "eula=true\n");
          fclose(fp);
          wrte_log("Created EULA\n");
        }

        if (inst_conf_file(inst_name, inst_root, &cfg) != 0) return -1;

        if (strt_inst(inst_name, inst_root, &cfg, "placeholder") < 0)
        {
          wrte_log("Failed to start instance '%s'", inst_name);
          return -1;
        }

        else wrte_log("Sucessfully started instance '%s'\n", inst_name);
      }

      else if (strcmp(edition, "bedrock") == 0 || strcmp(edition, "Bedrock") == 0)
      {
        if (inst_conf_file(inst_name, inst_root, &cfg) != 0) return -1;

        if (strt_inst(inst_name, inst_root, &cfg, "placeholder") < 0)
        {
          wrte_log("Failed to start instance '%s'\n", inst_name);
          return -1;
        }

        else wrte_log("Sucessfully started instance '%s'\n", inst_name);
      }

      else
      {
        wrte_log("Not valid edition '%s' must be java or bedrock\n", inst_name);
        return -1;
      }
    }
  }

  return 0;
}

int crt_inst(const char *inst_name, const char *inst_root)
{
  char edition[128], version[128], mod[128], min[64], max[64];
  
  int valid = 0;
  int valid2 = 0;
  do
  {
    printf("Java or Bedrock: ");
    fgets(edition, sizeof(edition), stdin);
    edition[strcspn(edition, "\r\n")] = '\0';

    if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0)
    {
      printf("Enter Java version (ex: %s): ", LATEST_JVA_VERS);
      fgets(version, sizeof(version), stdin);
      version[strcspn(version, "\r\n")] = '\0';

      do
      {
        printf("Enter mod loader (or enter vanilla for vanilla): ");
        fgets(mod, sizeof(mod), stdin);
        mod[strcspn(mod, "\r\n")] = '\0';  TODO: // add mod support

        if (strcmp(mod, "list") == 0)
        {
          printf
          (
            "Supported mod loaders:\n\n"

            "fabric\n"
            "forge\n"
            "neoforge\n"
            "quilt\n"
            "paper\n"
            "spigot\n"
          );
          
          continue;
        }

        else if
        (
          strcmp(mod, "vanilla") != 0 &&
          strcmp(mod, "fabric") != 0 &&
          strcmp(mod, "forge") != 0 &&
          strcmp(mod, "neoforge") != 0 &&
          strcmp(mod, "quilt") != 0 &&
          strcmp(mod, "paper") != 0 &&
          strcmp(mod, "spigot") != 0
        )
        {
          printf("Unkown mod loader: '%s'\n", mod);
          continue;
        }

        break;
      } while (!valid);

      do
      {
        printf("Enter minimum memory heap (MB): ");
        fgets(min, sizeof(min), stdin);
        min[strcspn(min, "\r\n")] = '\0';

        printf("Enter maximum memory heap (MB): ");
        fgets(max, sizeof(max), stdin);
        max[strcspn(max, "\r\n")] = '\0';

        if (strcmp(min, max) > 0)
        {
          printf("Minimum memory cannot be larger than maximum memory\n");
          continue;
        }

        break;
      } while (!valid2);

      printf("\nInstance info:\n"
        "  Name: %s\n"
        "  Edition: %s\n"
        "  Version: %s\n"
        "  Mod loader: %s\n"
        "  Minimum ram: %s\n"
        "  Maximum ram: %s\n",
        inst_name, edition, version, mod, min, max
      );

      char ans[10];
      printf("Press enter to create instance folder and config or press q to quit: ");
      fgets(ans, sizeof(ans), stdin);

      if (strcmp(ans, "q") == 0 || strcmp(ans, "Q") == 0 || strcmp(ans, "quit") == 0 || strcmp(ans, "Quit") == 0)
      {
        printf("Not creating instance\n");
        break;
      }

      if (write_conf(inst_root, inst_name, edition, version, mod, min, max, NULL, 9) != 0)
      {
        return -1;
      }

      break;
    }

    else if (strcmp(edition, "bedrock") == 0 || strcmp(edition, "Bedrock") == 0)
    {
      printf("Latest or preview: ");
      fgets(version, sizeof(version), stdin);
      version[strcspn(version, "\r\n")] = '\0';

      printf("\nInstance info:\n"
        "  Name: %s\n"
        "  Edition: %s\n"
        "  Version: %s\n",
        inst_name, edition, version
      );

      char ans[10];
      printf("Press enter to create instance folder and config or press q to quit: ");
      fgets(ans, sizeof(ans), stdin);

      if (strcmp(ans, "q") == 0 || strcmp(ans, "Q") == 0 || strcmp(ans, "quit") == 0 || strcmp(ans, "Quit") == 0)
      {
        printf("Not creating instance\n");
        break;
      }

      if (write_conf(inst_root, inst_name, "bedrock", version, NULL, NULL, NULL, NULL, 6) != 0)
      {
        return -1;
      }
    }

    else
    {
      printf("%s not a valid edition\n", edition);
      continue;
    }

    break;
  } while (!valid);

  return 0;
}