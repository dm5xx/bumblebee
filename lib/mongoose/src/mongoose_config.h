#pragma once

// Mongoose on Arduino-ESP32: lwIP BSD sockets, no filesystem access, no TLS.
#define MG_ARCH MG_ARCH_ESP32
#define MG_ENABLE_POSIX_FS 0
#define MG_ENABLE_MD5 0
// Largest accepted request: 32 rules with 200 character URLs are about 8 KB of JSON.
#define MG_MAX_RECV_SIZE (16UL * 1024UL)
