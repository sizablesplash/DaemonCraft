/*
 * Copyright (C) SizableSplash 2026
 */

#include <stdio.h>

typedef struct
{
  char name[1024];

  char edit[64];
  char ver[1024];
  char mod[128];
  char min[64];
  char max[64];

  char mod_vers[512];
  char mod_installer[512];

  char bds_vers[128];

  char exec[512];
  char jva_vrs[512];
  char nogui[256];

  char on_boot[64];
  char daemondeck[128];
  char web_server[128];

} inst_conf;

extern char
  dmncrft_root[1024],
  instances[1024],
  logs[1024],
  run_dir[1024],
  os_type[1024],
  jva_path[1024],
  jva_path_end[1024];

int main_conf_file(void);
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
);
int strt_inst(const char *inst_name, const char *inst_path, inst_conf *cfg, const char *console);
void list_conf(inst_conf *cfg);
int inst_conf_file(const char *inst_name, const char *inst_path, inst_conf *cfg);
int test_conf(const char *inst_name, const char *inst_path, inst_conf *cfg);
void bds_vers_check(char *check_vers, size_t buf, inst_conf *cfg);
int update_inst(const char *inst_name, const char *inst_path);
void test_all_conf(const char *arg);