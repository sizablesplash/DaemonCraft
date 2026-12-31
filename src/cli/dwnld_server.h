#include <stdio.h>

#define LATEST_JVA_VERS "26.4"

#define JAVA_URL "https://launchermeta.mojang.com/mc/game/version_manifest_v2.json"
#define BDS_URL "https://net-secondary.web.minecraft-services.net/api/v1.0/download/links"

#define FABRIC_META "https://meta.fabricmc.net/v2"
#define PAPER_FILL "https://fill.papermc.io/v3/projects/paper/versions"
#define FORGE_PROMOS "https://files.minecraftforge.net/net/minecraftforge/forge/promotions_slim.json"
#define FORGE_MAVEN "https://maven.minecraftforge.net/net/minecraftforge/forge"
#define NEO_META "https://maven.neoforged.net/releases/net/neoforged/neoforge/maven-metadata.xml"
#define NEO_MAVEN "https://maven.neoforged.net/releases/net/neoforged/neoforge"
#define QUILT_META "https://maven.quiltmc.org/repository/release/org/quiltmc/quilt-installer/maven-metadata.xml"
#define QUILT_MAVEN "https://maven.quiltmc.org/repository/release/org/quiltmc/quilt-installer"
#define SPIGOT_BT_URL "https://hub.spigotmc.org/jenkins/job/BuildTools/lastSuccessfulBuild/artifact/target/BuildTools.jar"


int dwnld_server(const char *inst_name, const char *inst_root, const char *edition, const char *version, const char *mod, char *bds_vers, size_t buf);
int update_inst(const char *inst_name, const char *inst_path);;
extern char *find_bedrock_url(const char *json, const char *type, char *bds_vers, size_t vers_cap);
extern unsigned char *https_get(const char *url, size_t *out_len);