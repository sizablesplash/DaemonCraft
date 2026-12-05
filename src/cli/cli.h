#include <stdio.h>
#include <string.h>

#include <dirent.h>
#include <sys/stat.h>

int cli(void);
int crt_inst(const char *inst_name);
int rm_inst(const char *inst_name);
int write_conf(const char *inst_root, const char *inst_name, const char *edition, const char *version, const char *mod, const char *min, const char *max, const char *bypass, int argc);
int dwnld_server(const char *inst_name, const char *inst_root, const char *edition, const char *version);
int inst_conf_file(const char *inst_name, const char *inst_path);
int strt_inst(const char *inst_name, const char *inst_path, const char *edition, const char *version, const char *mod, const char *min, const char *max);