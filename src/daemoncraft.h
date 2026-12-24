/*
 * Copyright (C) SizableSplash 2026
 */

#include "core/core.h"
#include "os/os.h"
#include "web/web.h"
#include "misc/misc.h"
#include "lib/lib.h"

#define DMNCRFT_VERS "0.2.0"
#define LATEST_JVA_VERS "26.4"

/*
 * 1.16.5 and below: Java 8
 * 1.17 – 1.20.4: Java 17
 * 1.20.5 – 1.21.11: Java 21
 * 26.1 and newer: Java 25
 */

// NOTE: ADD UPDATE BEDROCK SUPPORT & PUTTING PROPER VERSION NUMBER IN CONFIG

#define JAVA8  "1.16.5"  // less than or equal to
#define JAVA17 "1.17"    // greater than or equal to | less than 1.20.5
#define JAVA21 "1.20.5"  // greater than or equal to | less than 26.1
#define JAVA25 "26.1"    // greater than or equal to







/* leaving here for debugging

  printf("DEBUG edition len=%zu: ", strlen(edition));

  for (size_t i = 0; i < strlen(edition); i++) {
    printf("%02x ", (unsigned char)edition[i]);
  }
  printf("\n");
*/