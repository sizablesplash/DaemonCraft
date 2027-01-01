/*
 * Copyright (C) Sizable Splash
 */

#include <stdint.h>
#include <stdbool.h>

#define JVA_DEF_PPTYS \
  "accepts-transfers=false\n" \
  "allow-flight=false\n" \
  "allowed-connection-ids=\n" \
  "broadcast-console-to-ops=true\n" \
  "broadcast-rcon-to-ops=true\n" \
  "bug-report-link=\n" \
  "chat-spam-threshold-seconds=10\n" \
  "command-spam-threshold-seconds=10\n" \
  "difficulty=easy\n" \
  "enable-code-of-conduct=false\n" \
  "enable-jmx-monitoring=false\n" \
  "enable-legacy-status=true\n" \
  "enable-query=false\n" \
  "enable-rcon=false\n" \
  "enable-status=true\n" \
  "enforce-secure-profile=true\n" \
  "enforce-whitelist=false\n" \
  "entity-broadcast-range-percentage=100\n" \
  "force-gamemode=false\n" \
  "function-permission-level=2\n" \
  "gamemode=survival\n" \
  "generate-structures=true\n" \
  "generator-settings={}\n" \
  "hardcore=false\n" \
  "hide-online-players=false\n" \
  "initial-disabled-packs=\n" \
  "initial-enabled-packs=vanilla\n" \
  "key-rotation-period-seconds=60\n" \
  "level-name=world\n" \
  "level-seed=\n" \
  "level-type=minecraft\\:normal\n" \
  "log-ips=true\n" \
  "management-server-allowed-origins=\n" \
  "management-server-enabled=false\n" \
  "management-server-host=localhost\n" \
  "management-server-port=0\n" \
  "management-server-secret=nJTbyOZJXzXCwaD6DQcH1OOgwFarE4ZdbYR476yi\n" \
  "management-server-tls-enabled=true\n" \
  "management-server-tls-keystore=\n" \
  "management-server-tls-keystore-password=\n" \
  "max-chained-neighbor-updates=1000000\n" \
  "max-players=20\n" \
  "max-tick-time=60000\n" \
  "max-world-size=29999984\n" \
  "motd=A Minecraft Server\n" \
  "network-compression-threshold=256\n" \
  "online-mode=true\n" \
  "op-permission-level=4\n" \
  "pause-when-empty-seconds=60\n" \
  "player-idle-timeout=0\n" \
  "prevent-proxy-connections=false\n" \
  "query.port=25565\n" \
  "rate-limit=0\n" \
  "rcon.password=\n" \
  "rcon.port=25575\n" \
  "region-file-compression=deflate\n" \
  "require-resource-pack=false\n" \
  "resource-pack=\n" \
  "resource-pack-id=\n" \
  "resource-pack-prompt=\n" \
  "resource-pack-sha1=\n" \
  "server-ip=\n" \
  "\n" \
  "# if there isn't a server-port at the bottom, remove the '#'\n" \
  "#server-port=25565\n" \
  "\n" \
  "simulation-distance=10\n" \
  "spawn-protection=16\n" \
  "status-contact-details=\n" \
  "status-heartbeat-interval=0\n" \
  "sync-chunk-writes=true\n" \
  "text-filtering-config=\n" \
  "text-filtering-version=0\n" \
  "use-native-transport=true\n" \
  "view-distance=10\n" \
  "white-list=true\n"

#define BDRK_DEF_PPTYS \
  "server-name=Dedicated Server\n" \
  "gamemode=survival\n" \
  "force-gamemode=false\n" \
  "difficulty=easy\n" \
  "allow-cheats=false\n" \
  "max-players=10\n" \
  "online-mode=false\n" \
  "allow-list=false\n" \
  "\n" \
  "# if there isn't a server-port at the bottom, remove the '#'\n" \
  "#server-port=19132\n" \
  "\n\n" \
  "# server-ip=\n" \
  "# Local HTTP/TCP signaling bind address, not a UDP interface selector.\n" \
  "# Leave empty to bind signaling to all interfaces.\n" \
  "# Allowed values: Raw IPv4, raw or [bracketed] IPv6, or empty. Do not include a port or hostname.\n" \
  "\n" \
  "# server-public-ip=\n" \
  "# Must be set if the server is behind a NAT, firewall, or any other network configuration that requires port forwarding.\n" \
  "# Leave empty to advertise the host's own addresses.\n" \
  "# Allowed values: Raw IPv4, raw or [bracketed] IPv6, or empty. Do not include a port or hostname.\n" \
  "\n" \
  "# server-udp-ports=\n" \
  "# Configures UDP client transport ports. Defaults to the same value as `server-port`.\n" \
  "# Two modes are available:\n" \
  "#   1. Single UDP port shared by all clients.\n" \
  "#   2. UDP port range, where client connections are distributed across a range of ports but will reuse ports if the range is exhausted.\n" \
  "# Both modes support either the same local and public port value or a public:local mapping.\n" \
  "# Ranges on each side of `:` must be the same length.\n" \
  "# Examples:\n" \
  "#   server-udp-ports=19489                   (Single UDP port shared by all clients, local and public values are the same)\n" \
  "#   server-udp-ports=29489:19489             (Single UDP port shared by all clients, public port:29489 must map to local port:19489)\n" \
  "#   server-udp-ports=19400-19500             (UDP port range, local and public values are the same)\n" \
  "#   server-udp-ports=21200-21300:19400-19500 (UDP port range, public port range: 21200-21300 must map to local port range: 19400-19500)\n" \
  "\n" \
  "enable-lan-visibility=true\n" \
  "view-distance=32\n" \
  "tick-distance=4\n" \
  "server-performance-warning-threshold-ms=125\n" \
  "server-performance-warning-cooldown-minutes=2\n" \
  "persistent-ticking-area-max-count=10\n" \
  "persistent-ticking-area-max-chunks=100\n" \
  "transient-ticking-area-max-chunks=300\n" \
  "player-idle-timeout=30\n" \
  "\n" \
  "# allow-player-joining=true\n" \
  "# When set to 'false' players will not be able to join the server unless explicitly allowed by scripting (via AsyncPlayerJoinBeforeEvent)\n" \
  "# Allowed values: true, false\n" \
  "# Default: true\n"\
  "\n" \
  "max-threads=8\n" \
  "level-name=Bedrock level\n" \
  "\n" \
  "level-seed=\n" \
  "# Use to randomize the world\n" \
  "# Allowed values: Any string\n" \
  "\n" \
  "default-player-permission-level=member\n" \
  "texturepack-required=false\n" \
  "content-log-file-enabled=false\n" \
  "content-log-console-output-enabled=false\n" \
  "content-log-level=info\n" \
  "compression-threshold=1\n" \
  "compression-algorithm=zlib\n" \
  "server-authoritative-movement-strict=false\n" \
  "server-authoritative-dismount-strict=false\n" \
  "server-authoritative-entity-interactions-strict=false\n" \
  "server-authoritative-entity-attack-request-validation=disabled\n" \
  "server-authoritative-entity-attack-range-validation=disabled\n" \
  "server-authoritative-entity-attack-range-tolerance=0.5\n" \
  "player-position-acceptance-threshold=0.5\n" \
  "player-movement-action-direction-threshold=0.85\n" \
  "server-authoritative-block-breaking-pick-range-scalar=1.5\n" \
  "chat-restriction=None\n" \
  "disable-player-interaction=false\n" \
  "client-side-chunk-generation-enabled=true\n" \
  "block-network-ids-are-hashes=true\n" \
  "disable-persona=false\n" \
  "disable-custom-skins=false\n" \
  "server-build-radius-ratio=Disabled\n" \
  "allow-outbound-script-debugging=false\n" \
  "allow-inbound-script-debugging=false\n" \
  "\n" \
  "#force-inbound-debug-port=19144\n" \
  "# Locks the inbound (listen) debugger port, if not set then default 19144 will be used. Required when using script-debugger-auto-attach=listen mode.\n" \
  "\n" \
  "#script-debugger-listen-address=127.0.0.1\n" \
  "# Address used for inbound (listen) debugger mode. Defaults to loopback. Non-loopback addresses require script-debugger-passcode and expose debugging access to the network.\n" \
  "\n" \
  "script-debugger-auto-attach=disabled\n" \
  "\n" \
  "#script-debugger-auto-attach-connect-address=localhost:19144\n" \
  "# When auto attach mode is set to 'connect', use this address in the form host:port. Required for script-debugger-auto-attach=connect mode.\n" \
  "\n" \
  "#script-debugger-auto-attach-timeout=0\n" \
  "# Amount of time to wait at world load for debugger to attach.\n" \
  "\n" \
  "#script-debugger-passcode=\n" \
  "# VSCode will prompt user for passcode to connect.\n" \
  "\n" \
  "#script-watchdog-enable=true\n" \
  "# Enables the watchdog (default = true).\n" \
  "\n" \
  "#script-watchdog-enable-exception-handling=true\n" \
  "# Enables watchdog exception handling via the events.beforeWatchdogTerminate event (default = true).\n" \
  "\n" \
  "#script-watchdog-enable-shutdown=true\n" \
  "# Enables server shutdown in the case of an unhandled watchdog exception (default = true).\n" \
  "\n" \
  "#script-watchdog-hang-exception=true\n" \
  "# Throws a critical exception when a hang occurs, interrupting script execution (default = true).\n" \
  "\n" \
  "#script-watchdog-hang-threshold=10000\n" \
  "# Sets the watchdog threshold for single tick hangs (default = 10000 ms).\n" \
  "\n" \
  "#script-watchdog-spike-threshold=100\n" \
  "# Sets the watchdog threshold for single tick spikes.\n" \
  "# Warning is disabled if property left unset.\n" \
  "\n" \
  "#script-watchdog-slow-threshold=10\n" \
  "# Sets the watchdog threshold for slow scripts over multiple ticks.\n" \
  "# Warning is disabled if property left unset.\n" \
  "\n" \
  "#script-watchdog-memory-warning=100\n" \
  "# Produces a content log warning when the combined memory usage exceeds the given threshold (in megabytes).\n" \
  "# Setting this value to 0 disables the warning. (default = 100, max = 2000)\n" \
  "\n" \
  "#script-watchdog-memory-limit=250\n" \
  "# Saves and shuts down the world when the combined script memory usage exceeds the given threshold (in megabytes).\n" \
  "# Setting this value to 0 disables the limit. (default = 250, max = 2000)\n" \
  "\n" \
  "#diagnostics-capture-auto-start=false\n" \
  "# Starts a diagnostics capture session at level load (default = false)\n" \
  "\n" \
  "#diagnostics-capture-max-files=5\n" \
  "# Maximum number of diagnostics capture files to keep before cycling. (default = 5)\n" \
  "\n" \
  "#diagnostics-capture-max-file-size=2097152\n" \
  "# Max size in bytes of current diagnostics capture file before system will cycle to a new file. (default = 2097152, 2mb)\n" \
  "\n" \
  "#disable-client-vibrant-visuals=true\n" \
  "# If true, the server will tell clients to use the next best available graphics setting instead of Vibrant Visuals.\n" \
  "\n" \
  "#sentry-rate-limit-window=60\n" \
  "# The number of seconds in which to apply limits to scripting errors to Sentry.\n" \
  "# Default: 60\n" \
  "# Allowed values: Any positive integer, or 0 to disable limits\n" \
  "\n" \
  "#sentry-max-events-per-window=10\n" \
  "# The maximum number of events allowed in the specified time window.n" \
  "# Default: 10\n" \
  "# Allowed values: Any positive integer, or 0 to disable sending events to Sentry\n" \
  "\n" \
  "#enable-profiler=true\n" \
  "# If true, enable profiler support for performance analysis.\n" \
  "\n" \
  "#enable-editor-network-metrics=true\n" \
  "# If true, enable network metrics collection for displaying live diagnostics in the debugger\n" \
  "\n" \
  "#convert-world-to-editor-project=false\n" \
  "# If true and the server is launched with the Editor=true command line flag, an existing\n" \
  "# vanilla world will be upgraded to an editor project on load. Has no effect without Editor=true.\n" \
  "# Default: false\n"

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
void write_pptys(const char *inst_path, const char *edition, const char *pptys);
bool tcp_port_in_use(const char *bind_ip, uint16_t port);
bool udp_port_in_use(const char *bind_ip, uint16_t port);