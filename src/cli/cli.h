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

} inst_conf;

// Probably should re-write/scrap this
void cli(void);

int crt_inst(const char *inst_name, const char *inst_root);
int rm_inst(const char *inst_name, const char *inst_path);
int dwnld_server(const char *inst_name, const char *inst_root, const char *edition, const char *version, const char *mod, char *bds_vers, size_t buf);
extern char *find_bedrock_url(const char *json, const char *type, char *bds_vers, size_t vers_cap);
extern unsigned char *https_get(const char *url, size_t *out_len);
int inst_conf_file(const char *inst_name, const char *inst_path, inst_conf *cfg);
int test_conf(const char *inst_name, const char *inst_path, inst_conf *cfg);
void test_all_conf(const char *arg);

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

int strt_inst(const char *inst_name, const char *inst_path, inst_conf *cfg);
void list_conf(inst_conf *cfg);

int resume_inst(const char *inst_name, const char *inst_path);
int stop_inst(const char *inst_name, const char *inst_path);
int pid_file(const char *inst_path, const char *inst_name, FILE *fp, char *pid_char, size_t buf);
void list_insts(void);