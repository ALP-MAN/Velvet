/* kernel/vpk_loader.c - Multi-Arch VPK1 Package Verifier & Loader */
#include "../include/arch.h"
#include "../include/vpk.h"

static void vpk_print(const char* s) {
    while (*s) arch_serial_putc(*s++);
}

static void vpk_print_u32(uint32_t val) {
    char buf[12];
    int i = 0;
    if (val == 0) {
        arch_serial_putc('0');
        return;
    }
    while (val > 0) {
        buf[i++] = (char)('0' + (val % 10));
        val /= 10;
    }
    while (i > 0) {
        arch_serial_putc(buf[--i]);
    }
}

int vpk_validate_and_inspect(const void* pkg_buffer, uint32_t total_size) {
    if (!pkg_buffer || total_size < sizeof(vpk_header_t)) {
        vpk_print("[VPK] HATA: Gecersiz veya eksik paket boyutu.\n");
        return -1;
    }

    const vpk_header_t* hdr = (const vpk_header_t*)pkg_buffer;

    if (hdr->magic[0] != 'V' || hdr->magic[1] != 'P' ||
        hdr->magic[2] != 'K' || hdr->magic[3] != '1') {
        vpk_print("[VPK] HATA: Gecersiz VPK1 imzasi.\n");
        return -2;
    }

    if (hdr->format_version != 1 || (hdr->entry_offset + hdr->payload_size) > total_size) {
        vpk_print("[VPK] HATA: Paket baslik/boyut tutarsizligi.\n");
        return -3;
    }

    if (hdr->arch != VELVET_CURRENT_ARCH_CODE) {
        vpk_print("[VPK] HATA: Paket mimarisi aktif islemci (");
        vpk_print(VELVET_CURRENT_ARCH_NAME);
        vpk_print(") ile uyumsuz!\n");
        return -4;
    }

    vpk_print("[VPK] Yuklendi -> ");
    vpk_print(hdr->package_id);
    vpk_print(" v");
    vpk_print(hdr->version);
    vpk_print(" [");
    vpk_print(VELVET_CURRENT_ARCH_NAME);
    vpk_print("] (Payload: ");
    vpk_print_u32(hdr->payload_size);
    vpk_print(" bayt)\n");

    return 0;
}

const uint8_t* vpk_get_payload(const void* pkg_buffer, uint32_t total_size, uint32_t* out_size) {
    if (vpk_validate_and_inspect(pkg_buffer, total_size) != 0) {
        return 0;
    }
    const vpk_header_t* hdr = (const vpk_header_t*)pkg_buffer;
    if (out_size) *out_size = hdr->payload_size;
    return ((const uint8_t*)pkg_buffer) + hdr->entry_offset;
}