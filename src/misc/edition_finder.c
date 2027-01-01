/*
 * Copyright (C) Sizable Splash
 */

#include "../daemoncraft.h"

#define FILE_VERSION "1.0"

int edition_finder(const char *edition)
{
  /* Default is 0, 1 is java, 2 is bedrock, 3 is unknown */
  int value = 0;

  if
  (
    strcmp(edition, "java") == 0 ||
    strcmp(edition, "Java") == 0 ||
    strcmp(edition, "JAVA") == 0
  ) value = 1;

  else if
  (
    strcmp(edition, "bedrock") == 0 ||
    strcmp(edition ,"Bedrock") == 0 ||
    strcmp(edition, "BEDROCK") == 0
  ) value = 2;

  else value = 3;

  return value;
}

int mod_loader_finder(const char *mod_loader)
{
  /* Default is zero, 1 is vanilla, 2 is Fabric, 3 is Forge, 4 is NeoForge, 5 is Quilt, 6 is spigot, 7 is paper, 8 is unknown */
  int value = 0;

  if
  (
    strcmp(mod_loader, "vanilla") == 0 ||
    strcmp(mod_loader, "Vanilla") == 0 ||
    strcmp(mod_loader, "VANILLA") == 0 ||
    mod_loader[0] == '\0'
  ) value = 1;

  else if
  (
    strcmp(mod_loader, "fabric") == 0 ||
    strcmp(mod_loader, "Fabric") == 0 ||
    strcmp(mod_loader, "FABRIC") == 0
  ) value = 2;


  else if
  (
    strcmp(mod_loader, "forge") == 0 ||
    strcmp(mod_loader, "Forge") == 0 ||
    strcmp(mod_loader, "FORGE") == 0
  ) value = 3;

  else if
  (
    strcmp(mod_loader, "neoforge") == 0 ||
    strcmp(mod_loader, "Neoforge") == 0 ||
    strcmp(mod_loader, "NeoForge") == 0 ||
    strcmp(mod_loader, "NEOFORGE") == 0
  ) value = 4;

  else if
  (
    strcmp(mod_loader, "quilt") == 0 ||
    strcmp(mod_loader, "Quilt") == 0 ||
    strcmp(mod_loader, "QUILT") == 0
  ) value = 5;

  else if
  (
    strcmp(mod_loader, "spigot") == 0 ||
    strcmp(mod_loader, "Spigot") == 0 ||
    strcmp(mod_loader, "SPIGOT") == 0
  ) value = 6;

  else if
  (
    strcmp(mod_loader, "paper") == 0 ||
    strcmp(mod_loader, "Paper") == 0 ||
    strcmp(mod_loader, "PAPER") == 0
  ) value = 7;
  
  else value = 8;


  return value;
}