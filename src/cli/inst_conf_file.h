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

//  char daemondeck[128];
  char dmndck[128];
  char web_server[256];
  char listen_adr[128];
  char fpm_sock[1024];

} inst_conf;

extern char
  dmncrft_root[1024],
  instances[1024],
  logs[1024],
  run_dir[1024],
  os_type[1024],
  jva_path[1024],
  jva_path_end[1024],
  listen_addr[128],
  fpm_path[1024];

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
void test_all_conf(const char *arg);



/*
 * Config reader adapted from nginx's ngx_conf_file.[ch]
 * Copyright (C) Igor Sysoev
 * Copyright (C) Nginx, Inc.
 * See LICENSE.nginx for license description
 */

#define DC_MAX_ARGS      8
#define DC_MAX_WORD      1024

#define DC_NOARGS 0x00000001
#define DC_TAKE1 0x00000002
#define DC_TAKE2 0x00000004
#define DC_1MORE 0x00000100
#define DC_BLOCK 0x00000200

#define DC_ROOT 0x00010000
#define DC_SERVER 0x00020000
#define DC_MOD 0x00040000
#define DC_DMNDCK 0x00060000
#define DC_STARTUP 0x00080000
#define DC_DAEMON 0x00100000

typedef struct dc_conf dc_conf_t;
typedef struct dc_command dc_command_t;

typedef const char *(*dc_set_pt)(dc_conf_t *cf, const dc_command_t *cmd, void *conf);

struct dc_command
{
  const char *name;
  unsigned int type;
  dc_set_pt set;
  size_t offset;
  size_t size;
  unsigned int child;
};

struct dc_conf
{
  const char *file;
  unsigned int line;
  const char *pos, *end;
  const dc_command_t *commands;
  unsigned int context;

  int nargs;
  char args[DC_MAX_ARGS][DC_MAX_WORD];
};

#define DC_FIELD(st, f)  offsetof(st, f), sizeof(((st *) 0)->f)

#define DC_STR(name, ctx, st, f) \
  { name, (ctx)|DC_TAKE1, dc_set_str_slot, DC_FIELD(st, f), 0 }
#define DC_PATH(name, ctx, st, f) \
  { name, (ctx)|DC_TAKE1, dc_set_path_slot, DC_FIELD(st, f), 0 }
#define DC_SECTION(name, ctx, inner) \
  { name, (ctx)|DC_BLOCK|DC_NOARGS, dc_set_block, 0, 0, inner }
#define DC_NULL_COMMAND  { NULL, 0, NULL, 0, 0, 0 }

const char *dc_set_str_slot(dc_conf_t *cf, const dc_command_t *cmd, void *conf);
const char *dc_set_path_slot(dc_conf_t *cf, const dc_command_t *cmd, void *conf);
const char *dc_set_block(dc_conf_t *cf, const dc_command_t *cmd, void *conf);

int dc_conf_parse_file(const char *path, const dc_command_t *commands, void *conf);
int read_conf(const char *inst_name, const char *inst_conf_path, inst_conf *cfg);