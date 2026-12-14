CC         ?= gcc
CFLAGS     := -O2 -Wall -Wextra -Wno-unused-parameter -Wpointer-arith -pipe -g

# Paths
NGX_DIR    := src/web/nginx
NGX_OBJS   := $(NGX_DIR)/objs
LIBZIP_DIR := vendor/libzip-1.11.4

OBJS_DIR   := objs
BIN_OUT    := $(OBJS_DIR)/daemoncraft
SYS_BIN    := /usr/sbin/daemoncraft

# Include paths (DaemonCraft + vendor libzip + stripped NGINX headers)
INCS := \
	-Isrc \
	-I$(LIBZIP_DIR)/lib \
	-I$(LIBZIP_DIR)/build \
	-I$(NGX_DIR)/src/core \
	-I$(NGX_DIR)/src/event \
	-I$(NGX_DIR)/src/event/modules \
	-I$(NGX_DIR)/src/event/quic \
	-I$(NGX_DIR)/src/os/unix \
	-I$(NGX_DIR)/src/http \
	-I$(NGX_DIR)/src/http/modules \
	-I$(NGX_OBJS)

# DaemonCraft sources (excluding the NGINX subtree so its C files aren't compiled twice)
DC_SRCS := $(shell find src -path "$(NGX_DIR)" -prune -o -name "*.c" -print)
DC_OBJS := $(patsubst %.c,$(OBJS_DIR)/%.o,$(DC_SRCS))

# Stripped NGINX object files (built by NGINX's own Makefile inside $(NGX_DIR))
NGX_LINK_OBJS := \
	$(NGX_OBJS)/src/core/nginx.o \
	$(NGX_OBJS)/src/core/ngx_log.o \
	$(NGX_OBJS)/src/core/ngx_palloc.o \
	$(NGX_OBJS)/src/core/ngx_array.o \
	$(NGX_OBJS)/src/core/ngx_list.o \
	$(NGX_OBJS)/src/core/ngx_hash.o \
	$(NGX_OBJS)/src/core/ngx_buf.o \
	$(NGX_OBJS)/src/core/ngx_queue.o \
	$(NGX_OBJS)/src/core/ngx_output_chain.o \
	$(NGX_OBJS)/src/core/ngx_string.o \
	$(NGX_OBJS)/src/core/ngx_parse.o \
	$(NGX_OBJS)/src/core/ngx_parse_time.o \
	$(NGX_OBJS)/src/core/ngx_inet.o \
	$(NGX_OBJS)/src/core/ngx_file.o \
	$(NGX_OBJS)/src/core/ngx_crc32.o \
	$(NGX_OBJS)/src/core/ngx_murmurhash.o \
	$(NGX_OBJS)/src/core/ngx_siphash.o \
	$(NGX_OBJS)/src/core/ngx_md5.o \
	$(NGX_OBJS)/src/core/ngx_sha1.o \
	$(NGX_OBJS)/src/core/ngx_rbtree.o \
	$(NGX_OBJS)/src/core/ngx_radix_tree.o \
	$(NGX_OBJS)/src/core/ngx_slab.o \
	$(NGX_OBJS)/src/core/ngx_times.o \
	$(NGX_OBJS)/src/core/ngx_shmtx.o \
	$(NGX_OBJS)/src/core/ngx_connection.o \
	$(NGX_OBJS)/src/core/ngx_cycle.o \
	$(NGX_OBJS)/src/core/ngx_spinlock.o \
	$(NGX_OBJS)/src/core/ngx_rwlock.o \
	$(NGX_OBJS)/src/core/ngx_cpuinfo.o \
	$(NGX_OBJS)/src/core/ngx_conf_file.o \
	$(NGX_OBJS)/src/core/ngx_module.o \
	$(NGX_OBJS)/src/core/ngx_resolver.o \
	$(NGX_OBJS)/src/core/ngx_open_file_cache.o \
	$(NGX_OBJS)/src/core/ngx_crypt.o \
	$(NGX_OBJS)/src/core/ngx_data.o \
	$(NGX_OBJS)/src/core/ngx_json.o \
	$(NGX_OBJS)/src/core/ngx_json_parse.o \
	$(NGX_OBJS)/src/core/ngx_json_unescape.o \
	$(NGX_OBJS)/src/core/ngx_proxy_protocol.o \
	$(NGX_OBJS)/src/core/ngx_syslog.o \
	$(NGX_OBJS)/src/event/ngx_event.o \
	$(NGX_OBJS)/src/event/ngx_event_timer.o \
	$(NGX_OBJS)/src/event/ngx_event_posted.o \
	$(NGX_OBJS)/src/event/ngx_event_accept.o \
	$(NGX_OBJS)/src/event/ngx_event_udp.o \
	$(NGX_OBJS)/src/event/ngx_event_connect.o \
	$(NGX_OBJS)/src/event/ngx_event_pipe.o \
	$(NGX_OBJS)/src/os/unix/ngx_time.o \
	$(NGX_OBJS)/src/os/unix/ngx_errno.o \
	$(NGX_OBJS)/src/os/unix/ngx_alloc.o \
	$(NGX_OBJS)/src/os/unix/ngx_files.o \
	$(NGX_OBJS)/src/os/unix/ngx_socket.o \
	$(NGX_OBJS)/src/os/unix/ngx_recv.o \
	$(NGX_OBJS)/src/os/unix/ngx_readv_chain.o \
	$(NGX_OBJS)/src/os/unix/ngx_udp_recv.o \
	$(NGX_OBJS)/src/os/unix/ngx_send.o \
	$(NGX_OBJS)/src/os/unix/ngx_writev_chain.o \
	$(NGX_OBJS)/src/os/unix/ngx_udp_send.o \
	$(NGX_OBJS)/src/os/unix/ngx_udp_sendmsg_chain.o \
	$(NGX_OBJS)/src/os/unix/ngx_channel.o \
	$(NGX_OBJS)/src/os/unix/ngx_shmem.o \
	$(NGX_OBJS)/src/os/unix/ngx_process.o \
	$(NGX_OBJS)/src/os/unix/ngx_daemon.o \
	$(NGX_OBJS)/src/os/unix/ngx_setaffinity.o \
	$(NGX_OBJS)/src/os/unix/ngx_setproctitle.o \
	$(NGX_OBJS)/src/os/unix/ngx_posix_init.o \
	$(NGX_OBJS)/src/os/unix/ngx_user.o \
	$(NGX_OBJS)/src/os/unix/ngx_dlopen.o \
	$(NGX_OBJS)/src/os/unix/ngx_process_cycle.o \
	$(NGX_OBJS)/src/os/unix/ngx_linux_init.o \
	$(NGX_OBJS)/src/event/modules/ngx_epoll_module.o \
	$(NGX_OBJS)/src/os/unix/ngx_linux_sendfile_chain.o \
	$(NGX_OBJS)/src/core/ngx_bpf.o \
	$(NGX_OBJS)/src/core/ngx_regex.o \
	$(NGX_OBJS)/src/http/ngx_http.o \
	$(NGX_OBJS)/src/http/ngx_http_core_module.o \
	$(NGX_OBJS)/src/http/ngx_http_special_response.o \
	$(NGX_OBJS)/src/http/ngx_http_request.o \
	$(NGX_OBJS)/src/http/ngx_http_parse.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_log_module.o \
	$(NGX_OBJS)/src/http/ngx_http_request_body.o \
	$(NGX_OBJS)/src/http/ngx_http_variables.o \
	$(NGX_OBJS)/src/http/ngx_http_script.o \
	$(NGX_OBJS)/src/http/ngx_http_upstream.o \
	$(NGX_OBJS)/src/http/ngx_http_upstream_round_robin.o \
	$(NGX_OBJS)/src/http/ngx_http_file_cache.o \
	$(NGX_OBJS)/src/http/ngx_http_write_filter_module.o \
	$(NGX_OBJS)/src/http/ngx_http_header_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_chunked_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_range_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_gzip_filter_module.o \
	$(NGX_OBJS)/src/http/ngx_http_postpone_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_ssi_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_charset_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_userid_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_headers_filter_module.o \
	$(NGX_OBJS)/src/http/ngx_http_copy_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_not_modified_filter_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_static_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_autoindex_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_index_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_mirror_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_try_files_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_auth_basic_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_access_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_limit_conn_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_limit_req_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_geo_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_map_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_split_clients_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_referer_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_rewrite_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_proxy_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_fastcgi_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_uwsgi_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_scgi_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_tunnel_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_memcached_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_empty_gif_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_browser_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_hash_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_ip_hash_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_least_conn_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_least_time_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_random_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_keepalive_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_zone_module.o \
	$(NGX_OBJS)/src/http/modules/ngx_http_upstream_sticky_module.o \
	$(NGX_OBJS)/ngx_modules.o

LIBS := \
	$(LIBZIP_DIR)/build/lib/libzip.a \
	-lssl -lcrypto -lcurl -lcrypt -lpcre2-8 -lz \
	-Wl,-E

.PHONY: all nginx test install clean distclean

all: $(BIN_OUT)

# Compile the stripped NGINX .o files inside $(NGX_DIR)
nginx:
	$(MAKE) -C $(NGX_DIR) $(patsubst $(NGX_DIR)/%,%,$(NGX_LINK_OBJS))

# Compile each DaemonCraft .c file into objs/
$(OBJS_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCS) -c $< -o $@

# Default build: output binary at objs/daemoncraft
$(BIN_OUT): nginx $(DC_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(DC_OBJS) $(NGX_LINK_OBJS) $(LIBS) -o $@

# Build directly to /usr/sbin/daemoncraft instead of objs/daemoncraft
test: nginx $(DC_OBJS)
	rm -f $(SYS_BIN)
	$(CC) $(DC_OBJS) $(NGX_LINK_OBJS) $(LIBS) -o $(SYS_BIN)
	chmod 755 $(SYS_BIN)

# Copy built objs/daemoncraft to /usr/sbin/daemoncraft
install: $(BIN_OUT)
	rm -f $(SYS_BIN)
	cp $(BIN_OUT) $(SYS_BIN)
	chmod 755 $(SYS_BIN)

clean:
	rm -rf $(OBJS_DIR)

distclean: clean
	$(MAKE) -C $(NGX_DIR) clean