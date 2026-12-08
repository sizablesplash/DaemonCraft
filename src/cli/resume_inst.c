#include "../daemoncraft.h"

struct report
{
  pid_t pid;
  int err;
};   // supervisor -> launcher

static void sock_path(char *out, size_t n, const char *name)
{
  snprintf(out, n, RUN_DIR "/%s.sock", name);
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

  fprintf(stderr, "[attached to '%s' - Ctrl-D to detach]\n", inst_name);
  sleep(1);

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
        fprintf(stderr, "\n[connection closed]\n");
        break;
      }
      
      write_all(STDOUT_FILENO, buf, n);
    }
  }

  close(fd);
  return 0;
}