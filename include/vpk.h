/* include/vpk.h - Velvet 1.0 VPK1 Binary Format & Loader */
#ifndef VELVET_VPK_H
#define VELVET_VPK_H

#include <stdint.h>

typedef struct __attribute__((packed)) {
    char     magic[4];        /* "VPK1" (0..3) */
    uint16_t format_version;  /* 1      (4..5) */
    uint16_t arch;            /* 0x01=x86_64, 0x02=ia32, 0x03=armv7, 0x04=aarch64 (6..7) */
    char     package_id[24];  /* Null-terminated ID (8..31) */
    char     version[12];     /* Null-terminated Version (32..43) */
    uint32_t payload_size;    /* Makine kodu / veri boyutu (44..47) */
    uint32_t entry_offset;    /* Genellikle 64 (48..51) */
    uint8_t  reserved[12];    /* Hizalama (52..63) */
} vpk_header_t;

int vpk_validate_and_inspect(const void* pkg_buffer, uint32_t total_size);
const uint8_t* vpk_get_payload(const void* pkg_buffer, uint32_t total_size, uint32_t* out_size);

#endif