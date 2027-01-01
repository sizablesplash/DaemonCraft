/*
 * Copyright (C) SizableSplash 2026
 */

#define _GNU_SOURCE
#include "../daemoncraft.h"

#define FILE_VERS "1.2.2"

struct report
{
  pid_t pid;
  int err;
};

static void sock_path(char *out, size_t n, const char *name)
{
  snprintf(out, n, "%s/%s.sock", run_dir, name);
}

static int write_all(int fd, const char *buf, size_t len)
{
  while (len)
  {
    ssize_t n = write(fd, buf, len);

    if (n < 0)
    {
      if (errno == EINTR) continue; 
      
      return -1;
    }
    
    buf += n; len -= n;
  }

  return 0;
}

static int make_listener(const char *path)
{
  struct sockaddr_un a = { .sun_family = AF_UNIX };
  snprintf(a.sun_path, sizeof a.sun_path, "%s", path);

  int probe = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
  
  if (probe >= 0)
  {
    int alive = connect(probe, (struct sockaddr *)&a, sizeof a) == 0;
    close(probe);

    if (alive)
    {
      errno = EADDRINUSE;
      return -1; 
    }
  }

  unlink(path);
  int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);

  if (fd < 0) return -1;
  
  umask(077);
  
  if (bind(fd, (struct sockaddr *)&a, sizeof a) < 0 || listen(fd, 1) < 0)
  {
    close(fd);
    return -1;
  }

  return fd;
}


static int sig_wr;

static void on_sigchld(int sig)
{
  (void)sig;
  int e = errno;
  (void)!write(sig_wr, "x", 1);
  errno = e;
}

static void send_report(int fd, pid_t pid, int err)
{
  struct report r = { pid, err };
  (void)!write(fd, &r, sizeof r);
  close(fd);
}

static void emit(int logfd, int *client, const char *buf, ssize_t n)
{
  if (logfd >= 0) (void)!write(logfd, buf, n);

  if (*client >= 0 && write(*client, buf, n) < 0 && errno != EAGAIN && errno != EINTR)
  {
    close(*client);
    *client = -1;
  }
}

static void replay_backlog(int logfd, int client)
{
  struct stat st;
  char buf[16384];

  if (logfd < 0 || fstat(logfd, &st) < 0) return;

  off_t start = st.st_size > (off_t)sizeof buf ? st.st_size - (off_t)sizeof buf : 0;
  ssize_t n = pread(logfd, buf, sizeof buf, start);

  if (n > 0) (void)!write(client, buf, n);
}

static void run_supervisor(const char *name, const char *dir, char *const argv[], int report_fd)
{
  char spath[128], lpath[128];
  sock_path(spath, sizeof spath, name);
  snprintf(lpath, sizeof(lpath), "%s/%s.log", run_dir, name);

  int in_p[2], out_p[2], err_p[2], sig_p[2];

  if
  (
    pipe2(in_p, O_CLOEXEC) || pipe2(out_p, O_CLOEXEC) ||
    pipe2(err_p, O_CLOEXEC) || pipe2(sig_p, O_CLOEXEC | O_NONBLOCK)
  )
  {
    send_report(report_fd, -1, errno);
    _exit(1);
  }

  sig_wr = sig_p[1];

  int lfd = make_listener(spath);
  
  if (lfd < 0)
  {
    send_report(report_fd, -1, errno);
    _exit(1);
  }

  signal(SIGPIPE, SIG_IGN);
  struct sigaction sa =
  {
    .sa_handler = on_sigchld,
    .sa_flags = SA_RESTART | SA_NOCLDSTOP
  };
  
  sigemptyset(&sa.sa_mask);
  sigaction(SIGCHLD, &sa, NULL);

  pid_t child = fork();
  
  if (child < 0)
  {
    send_report(report_fd, -1, errno);
    _exit(1);
  }

  if (child == 0)
  {
    dup2(in_p[0], 0);
    dup2(out_p[1], 1);
    dup2(out_p[1], 2);

    int e;
    
    if (chdir(dir) == 0) execvp(argv[0], argv);

    e = errno;
    (void)!write(err_p[1], &e, sizeof e);
    _exit(127);
  }

  close(in_p[0]); close(out_p[1]); close(err_p[1]);

  int e = 0;
  
  if (read(err_p[0], &e, sizeof e) == (ssize_t)sizeof e)
  {
    waitpid(child, NULL, 0);
    unlink(spath);
    send_report(report_fd, -1, e);
    _exit(1);
  }
  
  close(err_p[0]);
  send_report(report_fd, child, 0);

  int logfd = open(lpath, O_RDWR | O_CREAT | O_APPEND | O_CLOEXEC, 0600);
  fcntl(out_p[0], F_SETFL, O_NONBLOCK);

  int client = -1, out_fd = out_p[0];
  char buf[4096];

  for (;;)
  {
    struct pollfd p[4] =
    {
      { lfd,      POLLIN, 0 },
      { out_fd,   POLLIN, 0 },
      { sig_p[0], POLLIN, 0 },
      { client,   POLLIN, 0 },
    };

    if (poll(p, 4, -1) < 0)
    {
      if (errno == EINTR) continue;
      
      break;
    }

    if (p[0].revents & POLLIN)
    {
      int c = accept4(lfd, NULL, NULL, SOCK_CLOEXEC | SOCK_NONBLOCK);
      if (c >= 0)
      {
        if (client >= 0) close(client);

        client = c;
        replay_backlog(logfd, client);
      }
    }

    if (p[1].revents & (POLLIN | POLLHUP))
    {
      ssize_t n = read(out_fd, buf, sizeof buf);
      
      if (n > 0) emit(logfd, &client, buf, n);

      else if (n == 0)
      {
        close(out_fd);
        out_fd = -1;
      }
    }

    if (p[3].fd == client && client >= 0 && (p[3].revents & (POLLIN | POLLHUP)))
    {
      ssize_t n = read(client, buf, sizeof buf);

      if (n > 0) (void)!write(in_p[1], buf, n);
      
      else if (n == 0 || (errno != EAGAIN && errno != EINTR))
      {
        close(client);
        client = -1;
      }
    }

    if (p[2].revents & POLLIN)
    {
      while (read(sig_p[0], buf, sizeof buf) > 0) ;
      
      if (waitpid(child, NULL, WNOHANG) == child)
      {
        ssize_t n;
      
        while (out_fd >= 0 && (n = read(out_fd, buf, sizeof buf)) > 0) emit(logfd, &client, buf, n);
      
        break;
      }
    }
  }

  if (client >= 0) close(client);

  unlink(spath);
  _exit(0);
}

pid_t launch_instance(const char *name, const char *dir, char *const argv[])
{
  mkdir(run_dir, 0700);

  int rp[2];
  if (pipe2(rp, O_CLOEXEC) < 0)
  {
    perror("pipe2");
    return -1;
  }

  fflush(stdout);
  pid_t p = fork();
  if (p < 0)
  {
    perror("fork");
    return -1;
  }

  if (p == 0)
  {
    setsid();
  
    if (fork() > 0) _exit(0);

    int nul = open("/dev/null", O_RDWR);
    dup2(nul, 0); dup2(nul, 1); dup2(nul, 2);
    close(rp[0]);
    run_supervisor(name, dir, argv, rp[1]);
  }

  close(rp[1]);
  waitpid(p, NULL, 0);

  struct report r;
  ssize_t n = read(rp[0], &r, sizeof r);
  close(rp[0]);

  if (n != (ssize_t)sizeof r)
  {
    fprintf(stderr, "Supervisor died during startup\n");
    return -1;
  }

  if (r.pid < 0)
  {
    fprintf(stderr, "Failed to start '%s': %s\n", name, strerror(r.err));
    return -1;
  }

  return r.pid;
}



int strt_dmndck(const char *inst_name, const char *inst_path, inst_conf *cfg)
{
  printf("\nCurrently not functioning, just leaving for reference\n\n");
  return -1;

  if (cfg->web_server[0] == '\0')
  {
    wrte_log("No web server specified\n");
    return -1;
  }

  pid_t pid = fork();

  if (pid < 0)
  {
    wrte_log("Fork failed\n");
    return -1;
  }

  else if (pid == 0)
  {
    if (setsid() < 0)
    {
      wrte_log("Setsid failed\n");
      return -1;
    }

    if (strcmp(cfg->web_server, "mongoose") == 0)
    {
      snprintf(fpm_path, sizeof(fpm_path), "%s", cfg->fpm_sock);
      snprintf(listen_addr, sizeof(listen_addr), "%s", cfg->listen_adr);

      if (mongoose() != 0) return -1;

      else exit(0);
    }

    else if (strcmp(cfg->web_server, "spyderfly") == 0)
    {
      if (spydrfly() != 0)
      {
        wrte_log("Failed to start SpyderFly\n");
        return -1;
      }

      else exit(0);
    }

    else
    {
      wrte_log("Unknown web server: '%s'\n", cfg->web_server);
      return -1;
    }
  }

  printf("%s started! PID: '%d'\n", inst_name, pid);
  
  char pid_path[1024];
  snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);
  FILE *fp = fopen(pid_path, "w");

  if (!fp) printf("Failed to create PID file\n");

  else
  {
    fprintf(fp, 
      "# this is to not be touched, removed, deleted, changed, or removed\n"
      "pid %d\n",
      pid
    );
  }

  return pid;

  TODO: // fix this
}

int strt_inst(const char *inst_name, const char *inst_path, inst_conf *cfg, const char *console)
{
  if (cfg->web_server[0] != '\0' && cfg->listen_adr[0] != '\0' && cfg->fpm_sock[0] != '\0')
  {
    if (strt_dmndck(inst_name, inst_path, cfg) < 0) return -1;
    else return 0;
  }

  char pptys[1024];
  snprintf(pptys, sizeof(pptys), "%s/server.properties", inst_path);
  FILE *ppty = fopen(pptys, "r");
  char *port;

  if (ppty)
  {
    int no = 0;
    char line[1024];
    while (fgets(line, sizeof(line), ppty) != NULL)
    {
      if (strncmp(line, "server-port=", 12) == 0)
      {
        port = line + 12;
        no = 1;
        break;
      }
    }

    fclose(ppty);
    
    if (no == 1)
    {
      int port_num = atoi(port);

      if (tcp_port_in_use(NULL, port_num) == true || udp_port_in_use(NULL, port_num) == true)
      {
        wrte_log("Port number '%d' in use by another program\n", port_num);
        return -1;
      }
    }
  }

  if (strncmp(cfg->listen_adr, "http://0.0.0.0:", 15) == 0)
  {
    port = cfg->listen_adr + 15;
    int port_num = atoi(port);

    if (tcp_port_in_use(NULL, port_num) != false && udp_port_in_use(NULL, port_num) != false)
    {
      wrte_log("Port number '%d' in use by another program\n", port_num);
      return -1;
    }
  }

  char inst_pid[1024];
  snprintf(inst_pid, sizeof(inst_pid), "%s/%s.pid", inst_path, inst_name);

  char pid_char[64];
  int pid_val = '\0';
  FILE *fp = fopen(inst_pid, "r");

  if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) == 0)
  {
    pid_val = atoi(pid_char);

    if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
    {
      printf("Instance '%s' is already running. PID: '%d'\n", inst_name, pid_val);
      return -1;
    }
  }

  int edition = edition_finder(cfg->edit);

  if (edition == 1)
  {
    char eula[1024];
    snprintf(eula, sizeof(eula), "%s/eula.txt", inst_path);
    struct stat st;

    if (stat(eula, &st) != 0)
    {
      FILE *fp = fopen(eula, "w");

      if (fp != NULL)
      {
        printf("\nBy starting the instance, you agree to the End User License Agreement (EULA) from Mojang https://www.minecraft.net/en-us/eula\n\n");
        fprintf(fp, "eula=true\n");
        fclose(fp);
      }
    }

    char *args[] = { cfg->jva_vrs, cfg->min, cfg->max, "-jar", cfg->exec, cfg->nogui, NULL };

    wrte_log("Execute command: '%s %s %s %s %s %s'\n", args[0], args[1], args[2], args[3], args[4], args[5]);

    pid_t pid = launch_instance(inst_name, inst_path, args);
    
    if (pid < 0) return -1;

    wrte_log("Started instance '%s' (PID %d)\n", inst_name, (int)pid);

    FILE *fp = fopen(inst_pid, "w");
    
    if (!fp) wrte_log("Failed to create PID file\n");

    else
    {
      fprintf(fp, 
        "# this is to not be touched, removed, deleted, changed, or removed\n"
        "pid %d\n",
        pid
      );

      fclose(fp);
    }

    if (strcmp(console, "-y") == 0)
    {
      if (resume_inst(inst_name, inst_path) != 0) return -1;

      else return (int)pid;
    }

    else if (strcmp(console, "-n") == 0) return (int)pid;

    char c[10];
    printf("Would you like to enter the instance console? y/n: ");
    fgets(c, sizeof(c), stdin);

    if ((strcmp(c, "y") || strcmp(c, "Y")) == 0)
    {
      if (resume_inst(inst_name, inst_path) != 0) return -1;
    }

    return (int)pid;
  }

  else if (edition == 2)
  {
    char *args[] = { cfg->exec, NULL };

    wrte_log("Execute command: '%s'\n", args[0]);

    pid_t pid = launch_instance(inst_name, inst_path, args);
    
    if (pid < 0) return -1;

    printf("Started instance '%s' (PID %d)\n", inst_name, (int)pid);

    char inst_pid[1024];
    snprintf(inst_pid, sizeof(inst_pid), "%s/%s.pid", inst_path, inst_name);
    FILE *fp = fopen(inst_pid, "w");
    
    if (!fp) printf("Failed to create PID file\n");

    else
    {
      fprintf(fp, 
        "# this is to not be touched, removed, deleted, changed, or removed\n"
        "pid %d\n",
        pid
      );

      fclose(fp);
    }

    if (strcmp(console, "-y") == 0)
    {
      if (resume_inst(inst_name, inst_path) != 0) return -1;

      else return (int)pid;
    }

    else if (strcmp(console, "-n") == 0) return (int)pid;

    char c[10];
    printf("Would you like to enter the instance console? y/n: ");
    fgets(c, sizeof(c), stdin);

    if ((strcmp(c, "y") || strcmp(c, "Y")) == 0)
    {
      if (resume_inst(inst_name, inst_path) != 0) return -1;
    }

    return (int)pid;
  }

  else
  {
    printf("Unknown edition: '%s' must be Java or Bedrock\n", cfg->edit);
    return -1;
  }

  return -1;
}

void start_all(void)
{
  DIR *dir = opendir(instances);
  if (dir == NULL)
  {
    printf("Failed to open instances directory\n");
    return;
  }

  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) 
  {
    if (entry->d_name[0] == '.') continue;
    
    if (strcmp(entry->d_name, "index.php") == 0 || strcmp(entry->d_name, "index.html") == 0) continue;

    char inst_name[1024], inst_path[1024];
    char pid_path[2048];
    struct stat st;

    snprintf(inst_name, sizeof(inst_name), "%s", entry->d_name);
    snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, inst_name);
    if (stat(inst_path, &st) != 0 || !S_ISDIR(st.st_mode))
    {
      continue;
    }

    snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);

    char pid_char[64];
    int pid_val = '\0';
    FILE *fp = fopen(pid_path, "r");

    if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) == 0)
    {
      pid_val = atoi(pid_char);

      if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
      {
        printf("Instance '%s' is currently active\n", inst_name);
      }

      else
      {
        inst_conf cfg = {0};

        if (inst_conf_file(inst_name, inst_path, &cfg) != 0) continue;

        else
        {
          if (strt_inst(inst_name, inst_path, &cfg, "-n") != 0) continue;

          else printf("Sucessfully started instance '%s'\n", inst_name);
        }
      }
    }

    else
    {
      inst_conf cfg = {0};
      if (inst_conf_file(inst_name, inst_path, &cfg) != 0) continue;

      else
      {
        if (strt_inst(inst_name, inst_path, &cfg, "-n") != 0) continue;

        else printf("Sucessfully started instance '%s'\n", inst_name);
      }
    }
  }

  closedir(dir);
  printf("\nAll instances started\n\n");

  return;
}