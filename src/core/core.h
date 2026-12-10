/*
 * Copyright (C) SizableSplash 2026
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define JAVA_URL "https://launchermeta.mojang.com/mc/game/version_manifest_v2.json"
#define BDS_URL "https://net-secondary.web.minecraft-services.net/api/v1.0/download/links"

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

  char exec[512];
  char jva_vrs[512];
  char nogui[256];

} inst_conf;

void wrte_log(const char *format, ...);