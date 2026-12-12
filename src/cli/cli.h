/*
 * Copyright (C) SizableSplash 2026
 */

#include <stdio.h>

// Probably should re-write/scrap this
void cli(void);

int crt_inst(const char *inst_name, const char *inst_root);
int rm_inst(const char *inst_name);
int dwnld_server(const char *inst_name, const char *inst_root, const char *edition, const char *version);
int inst_conf_file(const char *inst_name, const char *inst_path);

int write_conf
(
  const char *inst_root,
  const char *inst_name,
  const char *edition,
  const char *version,
  const char *mod,
  char *min,
  char *max,
  const char *bypass,
  int argc
);

int strt_inst
(
  const char *inst_name,
  const char *inst_path,
  const char *edition,
  const char *version,
  const char *mod,
  char *min,
  char *max,

  char *exec,
  char *jdk_path
);

int resume_inst(const char *inst_name, const char *inst_path);
int stop_inst(const char *inst_name, const char *inst_path);
int pid_file(const char *inst_path, const char *inst_name, FILE *fp, char *pid_char, size_t buf);

/* Misc feats */
int list_insts(void);