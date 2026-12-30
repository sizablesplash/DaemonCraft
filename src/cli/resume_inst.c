/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.0.1"

static void draw_console_chrome(const char *inst_name)
{
  struct winsize ws =
  {
    .ws_row = 24,
    .ws_col = 80
  };

  ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

  if (ws.ws_row < 4) ws.ws_row = 24;

  if (ws.ws_col < 20) ws.ws_col = 80;

  printf("\033[2;%dr", ws.ws_row - 1);

  printf("\033[1;1H\033[1;37;44m\033[K");
  printf("DaemonCraft instance '%s' console. Press CTRL + D to exit.", inst_name);

  printf("\033[0m\033[2;1H");
  fflush(stdout);
}

static void clear_console_chrome(void)
{
  struct winsize ws =
  {
    .ws_row = 24,
    .ws_col = 80
  };

  ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
  printf("\033[r\033[0m\033[%d;1H\033[K\n", ws.ws_row > 0 ? ws.ws_row : 24);
  fflush(stdout);
}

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


int resume_inst(const char *inst_name, const char *inst_path)
{
  struct sockaddr_un a =
  {
    .sun_family = AF_UNIX 
  };

  char path[128];
  sock_path(path, sizeof path, inst_name);
  snprintf(a.sun_path, sizeof a.sun_path, "%s", path);

  int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
  
  if (fd < 0 || connect(fd, (struct sockaddr *)&a, sizeof a) < 0)
  {
    fprintf(stderr, "Instance '%s' is not running\n", inst_name);
    return -1;
  }

  draw_console_chrome(inst_name);


  struct pollfd p[2] =
  {
    {
      STDIN_FILENO,
      POLLIN,
      0
    }, 
    
    {
      fd,
      POLLIN,
      0
    }
  };

  char buf[4096];
  const char *exit_msg = NULL;

  for (;;)
  {
    if (poll(p, 2, -1) < 0)
    {
      if (errno == EINTR) continue;
      
      break;
    }

    if (p[0].revents & (POLLIN | POLLHUP))
    {
      ssize_t n = read(STDIN_FILENO, buf, sizeof buf);

      if (n <= 0)
      {
        fprintf(stderr, "\n[detached]\n");
        break;
      }

      if (write_all(fd, buf, n) < 0) break;
    }
    
    if (p[1].revents & (POLLIN | POLLHUP))
    {
      ssize_t n = read(fd, buf, sizeof buf);
      
      if (n <= 0)
      {
        exit_msg = "\n[connection closed]\n";
        break;
      }
      
      write_all(STDOUT_FILENO, buf, n);
    }
  }

  clear_console_chrome();
  if (exit_msg)
  {
    fprintf(stderr, "%s", exit_msg);
  }

  close(fd);
  return 0;
}