/*
 * Copyright (C) Sizable Splash
 */

#include "../../daemoncraft.h"

int spydrfly(void)
{
  printf("Welcome to SpyderFly DaemonCraft branch!\n");

  if (spydrfly_conf() != 0) return -1;

  return 0;
}