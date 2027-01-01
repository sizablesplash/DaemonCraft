/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "1.0.2"

const char *jva_ppty[] =
{
"accepts-transfers",
  "allow-flight",
  "allowed-connection-ids",
  "broadcast-console-to-ops",
  "broadcast-rcon-to-ops",
  "bug-report-link",
  "chat-spam-threshold-seconds",
  "command-spam-threshold-seconds",
  "difficulty",
  "enable-code-of-conduct",
  "enable-jmx-monitoring",
  "enable-legacy-status",
  "enable-query",
  "enable-rcon",
  "enable-status",
  "enforce-secure-profile",
  "enforce-whitelist",
  "entity-broadcast-range-percentage",
  "force-gamemode",
  "function-permission-level",
  "gamemode",
  "generate-structures",
  "generator-settings",
  "hardcore",
  "hide-online-players",
  "initial-disabled-packs",
  "initial-enabled-packs",
  "key-rotation-period-seconds",
  "level-name",
  "level-seed",
  "level-type",
  "log-ips",
  "management-server-allowed-origins",
  "management-server-enabled",
  "management-server-host",
  "management-server-port",
  "management-server-secret",
  "management-server-tls-enabled",
  "management-server-tls-keystore",
  "management-server-tls-keystore-password",
  "max-chained-neighbor-updates",
  "max-players",
  "max-tick-time",
  "max-world-size",
  "motd",
  "network-compression-threshold",
  "online-mode",
  "op-permission-level",
  "pause-when-empty-seconds",
  "player-idle-timeout",
  "prevent-proxy-connections",
  "query.port",
  "rate-limit",
  "rcon.password",
  "rcon.port",
  "region-file-compression",
  "require-resource-pack",
  "resource-pack",
  "resource-pack-id",
  "resource-pack-prompt",
  "resource-pack-sha1",
  "server-ip",
  "server-port",
  "simulation-distance",
  "spawn-protection",
  "status-contact-details",
  "status-heartbeat-interval",
  "sync-chunk-writes",
  "text-filtering-config",
  "text-filtering-version",
  "use-native-transport",
  "view-distance",
  "white-list",
  NULL
  /*
accepts-transfers=false
allow-flight=false
allowed-connection-ids=
broadcast-console-to-ops=true
broadcast-rcon-to-ops=true
bug-report-link=
chat-spam-threshold-seconds=10
command-spam-threshold-seconds=10
difficulty=easy
enable-code-of-conduct=false
enable-jmx-monitoring=false
enable-legacy-status=true
enable-query=false
enable-rcon=false
enable-status=true
enforce-secure-profile=true
enforce-whitelist=false
entity-broadcast-range-percentage=100
force-gamemode=false
function-permission-level=2
gamemode=survival
generate-structures=true
generator-settings={}
hardcore=false
hide-online-players=false
initial-disabled-packs=
initial-enabled-packs=vanilla
key-rotation-period-seconds=60
level-name=world
level-seed=
level-type=minecraft\:normal
log-ips=true
management-server-allowed-origins=
management-server-enabled=false
management-server-host=localhost
management-server-port=0
management-server-secret=nJTbyOZJXzXCwaD6DQcH1OOgwFarE4ZdbYR476yi
management-server-tls-enabled=true
management-server-tls-keystore=
management-server-tls-keystore-password=
max-chained-neighbor-updates=1000000
max-players=20
max-tick-time=60000
max-world-size=29999984
motd=A Minecraft Server
network-compression-threshold=256
online-mode=true
op-permission-level=4
pause-when-empty-seconds=60
player-idle-timeout=0
prevent-proxy-connections=false
query.port=25565
rate-limit=0
rcon.password=
rcon.port=25575
region-file-compression=deflate
require-resource-pack=false
resource-pack=
resource-pack-id=
resource-pack-prompt=
resource-pack-sha1=
server-ip=
server-port=25565
simulation-distance=10
spawn-protection=16
status-contact-details=
status-heartbeat-interval=0
sync-chunk-writes=true
text-filtering-config=
text-filtering-version=0
use-native-transport=true
view-distance=10
white-list=true
  */
};

const char *bdrk_ppty[] =
{
  "server-name",
  "gamemode",
  "force-gamemode",
  "difficulty",
  "allow-cheats",
  "max-players",
  "online-mode",
  "allow-list",
  "server-port",
  "enable-lan-visibility",
  "view-distance",
  "tick-distance",
  "server-performance-warning-threshold-ms",
  "server-performance-warning-cooldown-minutes",
  "persistent-ticking-area-max-count",
  "persistent-ticking-area-max-chunks",
  "transient-ticking-area-max-chunks",
  "player-idle-timeout",
  "max-threads",
  "level-name",
  "level-seed",
  "default-player-permission-level",
  "texturepack-required",
  "content-log-file-enabled",
  "content-log-console-output-enabled",
  "content-log-level",
  "compression-threshold",
  "compression-algorithm",
  "server-authoritative-movement-strict",
  "server-authoritative-dismount-strict",
  "server-authoritative-entity-interactions-strict",
  "server-authoritative-entity-attack-request-validation",
  "server-authoritative-entity-attack-range-validation",
  "server-authoritative-entity-attack-range-tolerance",
  "player-position-acceptance-threshold",
  "player-movement-action-direction-threshold",
  "server-authoritative-block-breaking-pick-range-scalar",
  "chat-restriction",
  "disable-player-interaction",
  "client-side-chunk-generation-enabled",
  "block-network-ids-are-hashes",
  "disable-persona",
  "disable-custom-skins",
  "server-build-radius-ratio",
  "allow-outbound-script-debugging",
  "allow-inbound-script-debugging",

  "server-ip",
  "server-public-ip",
  "server-udp-ports",
  "allow-player-joining",
  "force-inbound-debug-port",
  "script-debugger-listen-address",
  "script-debugger-auto-attach",
  "script-debugger-auto-attach-connect-address",
  "script-debugger-auto-attach-timeout",
  "script-debugger-passcode",
  "script-watchdog-enable",
  "script-watchdog-enable-exception-handling",
  "script-watchdog-enable-shutdown",
  "script-watchdog-hang-exception",
  "script-watchdog-hang-threshold",
  "script-watchdog-spike-threshold",
  "script-watchdog-slow-threshold",
  "script-watchdog-memory-warning",
  "script-watchdog-memory-limit",
  "diagnostics-capture-auto-start",
  "diagnostics-capture-max-files",
  "diagnostics-capture-max-file-size",
  "disable-client-vibrant-visuals",
  "sentry-rate-limit-window",
  "sentry-max-events-per-window",
  "enable-profiler",
  "enable-editor-network-metrics",
  "convert-world-to-editor-project"

  /*

server-name=Dedicated Server
gamemode=survival
force-gamemode=false
difficulty=easy
allow-cheats=false
max-players=10
online-mode=true
allow-list=true
server-port=19132

# server-ip=
# Local HTTP/TCP signaling bind address, not a UDP interface selector.
# Leave empty to bind signaling to all interfaces.
# Allowed values: Raw IPv4, raw or [bracketed] IPv6, or empty. Do not include a port or hostname.

# server-public-ip=
# Must be set if the server is behind a NAT, firewall, or any other network configuration that requires port forwarding.
# Leave empty to advertise the host's own addresses.
# Allowed values: Raw IPv4, raw or [bracketed] IPv6, or empty. Do not include a port or hostname.

# server-udp-ports=
# Configures UDP client transport ports. Defaults to the same value as `server-port`.
# Two modes are available:
#   1. Single UDP port shared by all clients.
#   2. UDP port range, where client connections are distributed across a range of ports but will reuse ports if the range is exhausted.
# Both modes support either the same local and public port value or a public:local mapping.
# Ranges on each side of `:` must be the same length.
# Examples:
#   server-udp-ports=19489                   (Single UDP port shared by all clients, local and public values are the same)
#   server-udp-ports=29489:19489             (Single UDP port shared by all clients, public port:29489 must map to local port:19489)
#   server-udp-ports=19400-19500             (UDP port range, local and public values are the same)
#   server-udp-ports=21200-21300:19400-19500 (UDP port range, public port range: 21200-21300 must map to local port range: 19400-19500)

enable-lan-visibility=true
view-distance=32
tick-distance=4
server-performance-warning-threshold-ms=125
server-performance-warning-cooldown-minutes=2
persistent-ticking-area-max-count=10
persistent-ticking-area-max-chunks=100
transient-ticking-area-max-chunks=300
player-idle-timeout=30

# allow-player-joining=true
# When set to 'false' players will not be able to join the server unless explicitly allowed by scripting (via AsyncPlayerJoinBeforeEvent)
# Allowed values: true, false
# Default: true

max-threads=8
level-name=Bedrock level

level-seed=
# Use to randomize the world
# Allowed values: Any string

default-player-permission-level=member
texturepack-required=false
content-log-file-enabled=false
content-log-console-output-enabled=false
content-log-level=info
compression-threshold=1
compression-algorithm=zlib
server-authoritative-movement-strict=false
server-authoritative-dismount-strict=false
server-authoritative-entity-interactions-strict=false
server-authoritative-entity-attack-request-validation=disabled
server-authoritative-entity-attack-range-validation=disabled
server-authoritative-entity-attack-range-tolerance=0.5
player-position-acceptance-threshold=0.5
player-movement-action-direction-threshold=0.85
server-authoritative-block-breaking-pick-range-scalar=1.5
chat-restriction=None
disable-player-interaction=false
client-side-chunk-generation-enabled=true
block-network-ids-are-hashes=true
disable-persona=false
disable-custom-skins=false
server-build-radius-ratio=Disabled
allow-outbound-script-debugging=false
allow-inbound-script-debugging=false

#force-inbound-debug-port=19144
# Locks the inbound (listen) debugger port, if not set then default 19144 will be used. Required when using script-debugger-auto-attach=listen mode.

#script-debugger-listen-address=127.0.0.1
# Address used for inbound (listen) debugger mode. Defaults to loopback. Non-loopback addresses require script-debugger-passcode and expose debugging access to the network.

script-debugger-auto-attach=disabled

#script-debugger-auto-attach-connect-address=localhost:19144
# When auto attach mode is set to 'connect', use this address in the form host:port. Required for script-debugger-auto-attach=connect mode.

#script-debugger-auto-attach-timeout=0
# Amount of time to wait at world load for debugger to attach.

#script-debugger-passcode=
# VSCode will prompt user for passcode to connect.

#script-watchdog-enable=true
# Enables the watchdog (default = true).

#script-watchdog-enable-exception-handling=true
# Enables watchdog exception handling via the events.beforeWatchdogTerminate event (default = true).

#script-watchdog-enable-shutdown=true
# Enables server shutdown in the case of an unhandled watchdog exception (default = true).

#script-watchdog-hang-exception=true
# Throws a critical exception when a hang occurs, interrupting script execution (default = true).

#script-watchdog-hang-threshold=10000
# Sets the watchdog threshold for single tick hangs (default = 10000 ms).

#script-watchdog-spike-threshold=100
# Sets the watchdog threshold for single tick spikes.
# Warning is disabled if property left unset.

#script-watchdog-slow-threshold=10
# Sets the watchdog threshold for slow scripts over multiple ticks.
# Warning is disabled if property left unset.

#script-watchdog-memory-warning=100
# Produces a content log warning when the combined memory usage exceeds the given threshold (in megabytes).
# Setting this value to 0 disables the warning. (default = 100, max = 2000)

#script-watchdog-memory-limit=250
# Saves and shuts down the world when the combined script memory usage exceeds the given threshold (in megabytes).
# Setting this value to 0 disables the limit. (default = 250, max = 2000)

#diagnostics-capture-auto-start=false
# Starts a diagnostics capture session at level load (default = false)

#diagnostics-capture-max-files=5
# Maximum number of diagnostics capture files to keep before cycling. (default = 5)

#diagnostics-capture-max-file-size=2097152
# Max size in bytes of current diagnostics capture file before system will cycle to a new file. (default = 2097152, 2mb)

#disable-client-vibrant-visuals=true
# If true, the server will tell clients to use the next best available graphics setting instead of Vibrant Visuals.

#sentry-rate-limit-window=60
# The number of seconds in which to apply limits to scripting errors to Sentry.
# Default: 60
# Allowed values: Any positive integer, or 0 to disable limits

#sentry-max-events-per-window=10
# The maximum number of events allowed in the specified time window.
# Default: 10
# Allowed values: Any positive integer, or 0 to disable sending events to Sentry

#enable-profiler=true
# If true, enable profiler support for performance analysis.

#enable-editor-network-metrics=true
# If true, enable network metrics collection for displaying live diagnostics in the debugger

#convert-world-to-editor-project=false
# If true and the server is launched with the Editor=true command line flag, an existing
# vanilla world will be upgraded to an editor project on load. Has no effect without Editor=true.
# Default: false

  */
};



static const char *dc_keys[] =
{
  "min_ram", "max_ram", "exec", "jdk_vers", "cli", "on_boot", NULL
};

static int is_dc_key(const char *key)
{
  for (int i = 0; dc_keys[i]; i++)
  {
    if (strcmp(key, dc_keys[i]) == 0) return 1;
  }

  return 0;
}

static int is_jva_ppty(const char *key)
{
  for (int i = 0; jva_ppty[i]; i++)
  {
    if (strcmp(key, jva_ppty[i]) == 0) return 1;
  }

  return 0;
}

static char *read_file(const char *path)
{
  FILE *fp = fopen(path, "rb");
  if (!fp) return NULL;

  char *data = NULL;
  long size;

  if (fseek(fp, 0, SEEK_END) == 0 && (size = ftell(fp)) >= 0 && fseek(fp, 0, SEEK_SET) == 0)
  {
    data = malloc((size_t)size + 1);

    if (data && fread(data, 1, (size_t)size, fp) == (size_t)size) data[size] = '\0';

    else
    {
      free(data);
      data = NULL;
    }
  }

  fclose(fp);
  return data;
}

static FILE *open_tmp(const char *path, char *tmp, size_t n)
{
  struct stat st;

  if (stat(path, &st) != 0) return NULL;

  snprintf(tmp, n, "%s.tmp", path);
  unlink(tmp);

  int fd = open(tmp, O_WRONLY | O_CREAT | O_EXCL, 0600);
  if (fd < 0) return NULL;

  if (fchmod(fd, st.st_mode & 0777) != 0 || (geteuid() == 0 && fchown(fd, st.st_uid, st.st_gid) != 0))
  {
    close(fd);
    unlink(tmp);
    return NULL;
  }

  FILE *fp = fdopen(fd, "w");

  if (!fp)
  {
    close(fd);
    unlink(tmp);
  }

  return fp;
}

static int close_tmp(FILE *fp, const char *tmp)
{
  int bad = fflush(fp) != 0 || ferror(fp) || fsync(fileno(fp)) != 0;

  if (fclose(fp) != 0) bad = 1;

  if (bad) unlink(tmp);

  return bad ? -1 : 0;
}

static const char *prop_value(const char *line, const char *key, int *commented)
{
  *commented = 0;

  while (*line == ' ' || *line == '\t') line++;

  if (*line == '#')
  {
    *commented = 1;
    line++;

    while (*line == ' ' || *line == '\t') line++;
  }

  size_t len = strlen(key);

  if (strncmp(line, key, len) != 0 || line[len] != '=') return NULL;

  return line + len + 1;
}

static const char *find_prop(const char *data, const char *key, int *commented)
{
  const char *fallback = NULL;

  for (const char *p = data; *p; )
  {
    int c;
    const char *val = prop_value(p, key, &c);

    if (val && !c)
    {
      *commented = 0;
      return p;
    }

    if (val && !fallback) fallback = p;

    p += strcspn(p, "\n");
    if (*p) p++;
  }

  *commented = 1;
  return fallback;
}

static void list_prop(const char *data, const char *key)
{
  int commented;
  const char *line = find_prop(data, key, &commented);

  if (!line || commented)
  {
    printf("'%s' is not set\n", key);
    return;
  }

  int c;
  const char *val = prop_value(line, key, &c);
  printf("%s=%.*s\n", key, (int)strcspn(val, "\r\n"), val);
}

static int check_prop(const char *key, const char *old, const char *value)
{
  size_t old_len = old ? strcspn(old, "\r\n") : 0;

  if
  (
    ((old_len == 4 && strncmp(old, "true", 4) == 0) || (old_len == 5 && strncmp(old, "false", 5) == 0)) &&
    strcmp(value, "true") != 0 && strcmp(value, "false") != 0
  )
  {
    printf("'%s' must be 'true' or 'false'\n", key);
    return -1;
  }

  if
  (
    strcmp(key, "server-port") == 0 || strcmp(key, "server-portv6") == 0 ||
    strcmp(key, "query.port") == 0 || strcmp(key, "rcon.port") == 0
  )
  {
    char *end;
    long port = strtol(value, &end, 10);

    if (*value == '\0' || *end != '\0' || port < 1 || port > 65535)
    {
      printf("'%s' must be a number from 1 to 65535\n", key);
      return -1;
    }
  }

  return 0;
}

static int edit_prop(const char *path, const char *key, const char *value, int java)
{
  char *data = read_file(path);

  if (!data)
  {
    printf("Failed to read '%s'\n", path);
    return -1;
  }

  int commented, rc = -1;
  const char *line = find_prop(data, key, &commented);
  const char *old = NULL;

  if (line)
  {
    int c;
    old = prop_value(line, key, &c);
  }

  if (!line && !(java && is_jva_ppty(key)))
  {
    printf("Unknown setting '%s'\n", key);
    goto done;
  }

  if (check_prop(key, old, value) != 0) goto done;

  char tmp[1100];
  FILE *fp = open_tmp(path, tmp, sizeof(tmp));

  if (!fp)
  {
    printf("Failed to create temporary file for '%s'\n", path);
    goto done;
  }

  if (line)
  {
    const char *rest = line + strcspn(line, "\r\n");

    fwrite(data, 1, (size_t)(line - data), fp);
    fprintf(fp, "%s=%s", key, value);
    fputs(rest, fp);
  }

  else
  {
    size_t len = strlen(data);
    fputs(data, fp);
    fprintf(fp, "%s%s=%s\n", (len && data[len - 1] != '\n') ? "\n" : "", key, value);
  }

  if (close_tmp(fp, tmp) != 0 || rename(tmp, path) != 0)
  {
    printf("Failed to save '%s'\n", path);
    unlink(tmp);
    goto done;
  }

  printf("Set %s=%s\n", key, value);
  rc = 0;

done:

  free(data);
  return rc;
}

static const char *word_end(const char *p)
{
  if (*p == '"' || *p == '\'')
  {
    char quote = *p++;

    while (*p && *p != quote)
    {
      if (*p == '\\' && p[1]) p++;
      p++;
    }

    return *p ? p + 1 : p;
  }

  while (*p && !isspace((unsigned char)*p) && *p != ';' && *p != '{')
  {
    if (*p == '\\' && p[1]) p++;
    p++;
  }

  return p;
}

static void find_directive
(
  const char *p, const char *key,
  const char **val, const char **val_end, const char **close
)
{
  int depth = 0, startup = 0, words = 0, match = 0;
  const char *first = NULL;
  size_t first_len = 0;

  *val = *val_end = *close = NULL;

  while (*p)
  {
    if (isspace((unsigned char)*p)) p++;

    else if (*p == '#') p += strcspn(p, "\n");

    else if (*p == ';') { words = 0; p++; }

    else if (*p == '{')
    {
      depth++;

      if (depth == 2 && first_len == 7 && strncmp(first, "startup", 7) == 0) startup = 1;

      words = 0; p++;
    }

    else if (*p == '}')
    {
      if (startup && depth == 2)
      {
        *close = p;
        startup = 0;
      }

      depth--; words = 0; p++;
    }

    else
    {
      const char *end = word_end(p);

      if (words == 0)
      {
        first = p;
        first_len = (size_t)(end - p);
        match = startup && first_len == strlen(key) && strncmp(p, key, first_len) == 0;
      }

      else if (words == 1 && match)
      {
        *val = p;
        *val_end = end;
      }

      words++;
      p = end;
    }
  }
}

static void write_word(FILE *fp, const char *s)
{
  if (s[strcspn(s, " \t;{}#\"'\\")] == '\0')
  {
    fputs(s, fp);
    return;
  }

  fputc('"', fp);

  for (; *s; s++)
  {
    if (*s == '"' || *s == '\\') fputc('\\', fp);
    fputc(*s, fp);
  }

  fputc('"', fp);
}

static long ram_mb(const char *s)
{
  if (strncmp(s, "-Xms", 4) == 0 || strncmp(s, "-Xmx", 4) == 0) s += 4;

  if (!isdigit((unsigned char)*s)) return -1;

  char *end;
  long n = strtol(s, &end, 10);
  long mult = 1;

  if (*end == 'G' || *end == 'g') { mult = 1024; end++; }
  else if (*end == 'M' || *end == 'm') end++;

  if (*end != '\0' || n <= 0 || n > 1048576) return -1;

  return n * mult;
}

static int check_dc
(
  const char *inst_path, const inst_conf *cfg,
  const char *key, const char *value, char *out, size_t n
)
{
  int java = strcasecmp(cfg->edit, "java") == 0;
  struct stat st;

  if (!java && strcmp(key, "exec") != 0 && strcmp(key, "on_boot") != 0)
  {
    printf("'%s' only applies to Java instances\n", key);
    return -1;
  }

  snprintf(out, n, "%s", value);

  if (strcmp(key, "min_ram") == 0 || strcmp(key, "max_ram") == 0)
  {
    int is_min = key[1] == 'i';
    long mb = ram_mb(value);
    long other = ram_mb(is_min ? cfg->max : cfg->min);

    if (mb < 0)
    {
      printf("Invalid memory size '%s'. Examples: 2000M, 4G\n", value);
      return -1;
    }

    if (other > 0 && (is_min ? mb >= other : mb <= other))
    {
      printf("min_ram must be smaller than max_ram (other value is %ldM)\n", other);
      return -1;
    }

    snprintf(out, n, "%s%ldM", is_min ? "-Xms" : "-Xmx", mb);
  }

  else if (strcmp(key, "exec") == 0)
  {
    char path[2048];
    snprintf(path, sizeof(path), "%s/%s", inst_path, value);

    if (stat(path, &st) != 0 || !S_ISREG(st.st_mode))
    {
      printf("'%s' does not exist\n", path);
      return -1;
    }
  }

  else if (strcmp(key, "jdk_vers") == 0 && (stat(value, &st) != 0 || !S_ISREG(st.st_mode)))
  {
    printf("No Java binary at '%s'\n", value);
    return -1;
  }

  else if (strcmp(key, "on_boot") == 0 && strcmp(value, "start") != 0 && strcmp(value, "none") != 0)
  {
    printf("on_boot must be 'start' or 'none'\n");
    return -1;
  }

  return 0;
}

static int edit_dc
(
  const char *inst_name, const char *inst_path, const char *path,
  const inst_conf *cfg, const char *key, const char *value
)
{
  char fixed[512];

  if (strlen(value) >= 256)
  {
    printf("Value is too long\n");
    return -1;
  }

  if (check_dc(inst_path, cfg, key, value, fixed, sizeof(fixed)) != 0) return -1;

  char *data = read_file(path);

  if (!data)
  {
    printf("Failed to read '%s'\n", path);
    return -1;
  }

  const char *val, *val_end, *close;
  find_directive(data, key, &val, &val_end, &close);

  int rc = -1;
  char tmp[1100];
  FILE *fp = NULL;

  if (!val && !close) printf("No startup { } block in '%s'\n", path);

  else if (!(fp = open_tmp(path, tmp, sizeof(tmp)))) printf("Failed to create temporary file for '%s'\n", path);

  else
  {
    if (val)
    {
      fwrite(data, 1, (size_t)(val - data), fp);
      write_word(fp, fixed);
      fputs(val_end, fp);
    }

    else
    {
      const char *at = close;

      while (at > data && (at[-1] == ' ' || at[-1] == '\t')) at--;

      fwrite(data, 1, (size_t)(at - data), fp);

      if (at > data && at[-1] != '\n') fputc('\n', fp);

      fprintf(fp, "    %s ", key);
      write_word(fp, fixed);
      fputs(";\n", fp);
      fputs(at, fp);
    }

    inst_conf check = {0};

    if (close_tmp(fp, tmp) != 0 || read_conf(inst_name, tmp, &check) != 0 || rename(tmp, path) != 0)
    {
      printf("Failed to save '%s', nothing changed\n", path);
      unlink(tmp);
    }

    else
    {
      printf("Set %s to '%s'\n", key, fixed);
      rc = 0;
    }
  }

  free(data);
  return rc;
}

static const char *dc_current(const inst_conf *cfg, const char *key)
{
  if (strcmp(key, "min_ram") == 0) return cfg->min;
  if (strcmp(key, "max_ram") == 0) return cfg->max;
  if (strcmp(key, "exec") == 0) return cfg->exec;
  if (strcmp(key, "jdk_vers") == 0) return cfg->jva_vrs;
  if (strcmp(key, "cli") == 0) return cfg->nogui;
  return cfg->on_boot;
}

int edit_conf(const char *inst_name, const char *inst_path, const char *option, const char *key, const char *value)
{
  printf("\nFunctional, but not yet considered \"release ready\"\n\n");

  char prop_path[1024], conf_path[1024];
  snprintf(prop_path, sizeof(prop_path), "%s/server.properties", inst_path);
  snprintf(conf_path, sizeof(conf_path), "%s/%s.conf", inst_path, inst_name);

  int list = strcmp(option, "--list") == 0;

  if (!list && strcmp(option, "--edit") != 0)
  {
    printf("Unknown option '%s'. Use --list or --edit\n", option);
    return -1;
  }

  if (!list && (!key || !value))
  {
    printf("Usage: --edit [setting] [value]\n");
    return -1;
  }

  if (key && strcmp(key, "port") == 0) key = "server-port";

  inst_conf cfg = {0};
  if (read_conf(inst_name, conf_path, &cfg) != 0) return -1;

  int java = strcasecmp(cfg.edit, "java") == 0;

  if (list)
  {
    if (key && is_dc_key(key))
    {
      printf("%s: '%s'\n", key, dc_current(&cfg, key));
      return 0;
    }

    char *data = read_file(prop_path);

    if (!key)
    {
      for (int i = 0; dc_keys[i]; i++) printf("%s: '%s'\n", dc_keys[i], dc_current(&cfg, dc_keys[i]));

      if (data) printf("\nserver.properties:\n%s", data);
    }

    else if (data) list_prop(data, key);

    if (!data) printf("No server.properties yet (start the server once to create it)\n");

    int rc = data ? 0 : -1;
    free(data);
    return rc;
  }

  if (strpbrk(value, "\r\n"))
  {
    printf("Value cannot contain a new line\n");
    return -1;
  }

  int rc = is_dc_key(key)
    ? edit_dc(inst_name, inst_path, conf_path, &cfg, key, value)
    : edit_prop(prop_path, key, value, java);

  if (rc == 0)
  {
    char pid_path[1024], pid_char[512];
    snprintf(pid_path, sizeof(pid_path), "%s/%s.pid", inst_path, inst_name);
    FILE *fp = fopen(pid_path, "r");

    if (pid_file(inst_path, inst_name, fp, pid_char, sizeof(pid_char)) == 0)
    {
      int pid_val = atoi(pid_char);

      if (kill((pid_t)pid_val, 0) == 0 || errno == EPERM)
      {
        printf("Restart instance '%s' to make changes take effect\n", inst_name);
      }
    }

    return 0;
  }

  return rc;
}