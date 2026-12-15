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

void wrte_log(const char *format, ...);
int dmncrf_daemon(void);