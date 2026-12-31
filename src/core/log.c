/*
 * Copyright (C) Sizable Splash
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.0.1"

void log_timestamp(FILE *log, const char *format, va_list args)
{
  time_t now = time(NULL);
  char *timestamp = ctime(&now);
  timestamp[strcspn(timestamp, "\n")] = 0;

  vprintf(format, args);

  if (logs[0] == '\0') return;

  fprintf(log, "[%s] ", timestamp);
  vfprintf(log, format, args);
}

void wrte_log(const char *format, ...)
{
  char log_file[4096];

  time_t raw_time = time(NULL);
  struct tm *info = localtime(&raw_time);
  
  char date[128];
  strftime(date, sizeof(date), "%Y-%m-%d", info);

  snprintf(log_file, sizeof(log_file), "%s/%s.log", logs, date);
  FILE *log = fopen(log_file, "a");

  if (log == NULL) return;

  va_list args;
  va_start(args, format);
  log_timestamp(log, format, args);
  va_end(args);

  fclose(log);
}