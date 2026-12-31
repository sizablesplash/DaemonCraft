/*
 * Copyright (C) SizableSplash 2026
 */

#include <stdio.h>

#include "dwnld_server.h"
#include "inst_conf_file.h"

void cli(void);
void list_insts(void);
int crt_inst(const char *inst_name, const char *inst_root);
int rm_inst(const char *inst_name, const char *inst_path);
int resume_inst(const char *inst_name, const char *inst_path);
int stop_inst(const char *inst_name, const char *inst_path);
void start_all(void);
void stop_all(void);
int pid_file(const char *inst_path, const char *inst_name, FILE *fp, char *pid_char, size_t buf);
int edit_conf(const char *inst_name, const char *inst_path, const char *option, const char *key, const char *value);
int inst_status(const char *inst_name, const char *inst_path);