#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define JAVA_URL "https://launchermeta.mojang.com/mc/game/version_manifest_v2.json"

typedef struct
{
  char name[1024];

  char edit[64];
  char ver[1024];
  char mod[128];
  char min[64];
  char max[64];

} inst_conf;

void wrte_log(const char *format, ...);