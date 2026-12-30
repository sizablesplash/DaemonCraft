#include "../daemoncraft.h"

#define FILE_VERS "1.0"

int inst_status(const char *inst_name, const char *inst_path)
{
  const char *status = "\033[31mInactive\033[0m";
  char pid_char[1024], pid_path[1024];
  snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);
  FILE *fp = fopen(pid_path, "r");

  if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) == 0)
  {
    int pid = atoi(pid_char);

    if (kill((pid_t)pid, 0) == 0 || errno == EPERM)
    {
      status = "\033[32mActive\033[0m";
    }
  }

  printf("  \n%s:\n  Status: %s", inst_name, status);

  if (strcmp(status, "\033[32mActive\033[0m") == 0)
  {
    printf("  PID: '%s'\n", pid_char);
    printf("  server port: ");

    char pptys[1024];
    char *server_port = "UNKOWN";
    snprintf(pptys, sizeof(pptys), "%s/server.properties", inst_path);
    FILE *fp = fopen(pptys, "r");

    if (fp != NULL)
    {
      char line[2048];
      while (fgets(line, sizeof(line), fp) != NULL)
      {
        if (strncmp(line, "server-port=", 12) == 0)
        {
          line[strcspn(line, "\r\n")] = '\0';
          server_port = line + 12;
          break;
        }
      }

      fclose(fp);
    }

    printf("'%s'\n", server_port);
  }

  else printf("\n");

  // add a way to do port and player count too

  printf("\n");
  return 0;
}