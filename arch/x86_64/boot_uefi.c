/* arch/x86_64/boot_uefi.c - Velvet 1.0 x86_64 UEFI, GOP, Keyboard & Mouse Entry */
#include "../../include/arch.h"
#include "../../include/fb.h"

#define COM1_PORT 0x3F8

typedef uint64_t EFI_STATUS;
typedef void* EFI_HANDLE;

typedef struct {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
} EFI_GUID;

typedef struct {
    uint64_t Signature;
    uint32_t Revision;
    uint32_t HeaderSize;
    uint32_t CRC32;
    uint32_t Reserved;
} EFI_TABLE_HEADER;

/* UEFI Simple Text Input Protocol (Klavye) */
typedef struct {
    uint16_t ScanCode;
    uint16_t UnicodeChar;
} EFI_INPUT_KEY;

typedef struct _EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    void* Reset;
    EFI_STATUS(__attribute__((ms_abi))* ReadKeyStroke)(
        struct _EFI_SIMPLE_TEXT_INPUT_PROTOCOL* This,
        EFI_INPUT_KEY* Key
        );
} EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

/* UEFI Simple Pointer Protocol (Fare) */
typedef struct {
    int32_t RelativeMovementX;
    int32_t RelativeMovementY;
    int32_t RelativeMovementZ;
    uint8_t LeftButton;
    uint8_t RightButton;
} EFI_SIMPLE_POINTER_STATE;

typedef struct _EFI_SIMPLE_POINTER_PROTOCOL {
    void* Reset;
    EFI_STATUS(__attribute__((ms_abi))* GetState)(
        struct _EFI_SIMPLE_POINTER_PROTOCOL* This,
        EFI_SIMPLE_POINTER_STATE* State
        );
    void* WaitForInput;
    void* Mode;
} EFI_SIMPLE_POINTER_PROTOCOL;

/* UEFI Simple Text Output Protocol */
typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    void* Reset;
    EFI_STATUS(__attribute__((ms_abi))* OutputString)(
        struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This,
        const uint16_t* String
        );
} EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

/* UEFI Graphics Output Protocol (GOP) */
typedef struct {
    uint32_t Version;
    uint32_t HorizontalResolution;
    uint32_t VerticalResolution;
    uint32_t PixelFormat;
    uint32_t PixelInformation[4];
    uint32_t PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef struct {
    uint32_t MaxMode;
    uint32_t Mode;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION* Info;
    uint64_t SizeOfInfo;
    uint64_t FrameBufferBase;
    uint64_t FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

typedef struct {
    void* QueryMode;
    void* SetMode;
    void* Blt;
    EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE* Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;

/* EFI_BOOT_SERVICES - Resmi UEFI 2.x Tablo Dizilimi */
typedef struct {
    EFI_TABLE_HEADER Hdr;
    void* RaiseTPL;
    void* RestoreTPL;
    void* AllocatePages;
    void* FreePages;
    void* GetMemoryMap;
    void* AllocatePool;
    void* FreePool;
    void* CreateEvent;
    void* SetTimer;
    void* WaitForEvent;
    void* SignalEvent;
    void* CloseEvent;
    void* CheckEvent;
    void* InstallProtocolInterface;
    void* ReinstallProtocolInterface;
    void* UninstallProtocolInterface;
    void* HandleProtocol;
    void* Reserved;
    void* RegisterProtocolNotify;
    void* LocateHandle;
    void* LocateDevicePath;
    void* InstallConfigurationTable;
    void* LoadImage;
    void* StartImage;
    void* Exit;
    void* UnloadImage;
    void* ExitBootServices;
    void* GetNextMonotonicCount;
    void* Stall;
    void* SetWatchdogTimer;
    void* ConnectController;
    void* DisconnectController;
    void* OpenProtocol;
    void* CloseProtocol;
    void* OpenProtocolInformation;
    void* ProtocolsPerHandle;
    void* LocateHandleBuffer;
    EFI_STATUS(__attribute__((ms_abi))* LocateProtocol)(
        EFI_GUID* Protocol,
        void* Registration,
        void** Interface
        );
} EFI_BOOT_SERVICES;

typedef struct {
    EFI_TABLE_HEADER Hdr;
    uint16_t* FirmwareVendor;
    uint32_t FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL* ConIn;
    EFI_HANDLE ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut;
    EFI_HANDLE StandardErrorHandle;
    void* StdErr;
    void* RuntimeServices;
    EFI_BOOT_SERVICES* BootServices;
} EFI_SYSTEM_TABLE;

static EFI_SIMPLE_TEXT_INPUT_PROTOCOL* g_con_in = 0;
static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* g_con_out = 0;
static EFI_SIMPLE_POINTER_PROTOCOL* g_mouse = 0;

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

void arch_early_init(void) {
    outb(COM1_PORT + 1, 0x00);
    outb(COM1_PORT + 3, 0x80);
    outb(COM1_PORT + 0, 0x01);
    outb(COM1_PORT + 1, 0x00);
    outb(COM1_PORT + 3, 0x03);
    outb(COM1_PORT + 2, 0xC7);
    outb(COM1_PORT + 4, 0x0B);
}

void arch_serial_putc(char c) {
    while ((inb(COM1_PORT + 5) & 0x20) == 0);
    outb(COM1_PORT, (uint8_t)c);

    if (g_con_out && g_con_out->OutputString) {
        if (c == '\n') {
            uint16_t crlf[3] = { L'\r', L'\n', 0 };
            g_con_out->OutputString(g_con_out, crlf);
        }
        else {
            uint16_t buf[2] = { (uint16_t)(uint8_t)c, 0 };
            g_con_out->OutputString(g_con_out, buf);
        }
    }
}

char arch_getc(void) {
    if (g_con_in && g_con_in->ReadKeyStroke) {
        EFI_INPUT_KEY key;
        if (g_con_in->ReadKeyStroke(g_con_in, &key) == 0) {
            if (key.UnicodeChar == L'\r' || key.UnicodeChar == L'\n') return '\n';
            if (key.UnicodeChar == 0x0008) return '\b';
            if (key.UnicodeChar >= 32 && key.UnicodeChar <= 126) {
                return (char)key.UnicodeChar;
            }
        }
    }
    return 0;
}

int arch_mouse_poll(int32_t* dx, int32_t* dy, int* left_btn) {
    if (g_mouse && g_mouse->GetState) {
        EFI_SIMPLE_POINTER_STATE st;
        if (g_mouse->GetState(g_mouse, &st) == 0) {
            int32_t move_x = st.RelativeMovementX / 6000;
            int32_t move_y = st.RelativeMovementY / 6000;

            /* Asiri hizli sicramalari onle (kare basina en fazla 18 px) */
            if (move_x > 18) move_x = 18;
            if (move_x < -18) move_x = -18;
            if (move_y > 18) move_y = 18;
            if (move_y < -18) move_y = -18;

            if (dx) *dx = move_x;
            if (dy) *dy = move_y;
            if (left_btn) *left_btn = st.LeftButton ? 1 : 0;
            return 1;
        }
    }
    return 0;
}

void arch_halt(void) {
    while (1) {
        __asm__ volatile ("hlt");
    }
}

extern void kernel_main(uint32_t magic, uint32_t addr);

EFI_STATUS __attribute__((ms_abi)) efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE* SystemTable) {
    (void)ImageHandle;
    if (SystemTable) {
        g_con_in = SystemTable->ConIn;
        g_con_out = SystemTable->ConOut;

        EFI_GUID gop_guid = { 0x9042a9de, 0x23dc, 0x4a38,{ 0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a } };
        EFI_GUID mouse_guid = { 0x31878c87, 0x0b75, 0x11d5,{ 0x9a, 0x4f, 0x00, 0x90, 0x27, 0x3f, 0xc1, 0x4d } };
        EFI_GRAPHICS_OUTPUT_PROTOCOL* gop = 0;

        if (SystemTable->BootServices && SystemTable->BootServices->LocateProtocol) {
            EFI_STATUS status = SystemTable->BootServices->LocateProtocol(&gop_guid, 0, (void**)&gop);
            if (status == 0 && gop && gop->Mode && gop->Mode->Info && gop->Mode->FrameBufferBase != 0) {
                int is_bgr = (gop->Mode->Info->PixelFormat == 1) ? 1 : 0;
                fb_init(
                    (uint32_t*)(uintptr_t)gop->Mode->FrameBufferBase,
                    gop->Mode->Info->HorizontalResolution,
                    gop->Mode->Info->VerticalResolution,
                    gop->Mode->Info->PixelsPerScanLine,
                    is_bgr
                );
                g_con_out = 0;
            }
            SystemTable->BootServices->LocateProtocol(&mouse_guid, 0, (void**)&g_mouse);
        }
    }

    kernel_main(0x56454C56, 0);
    return 0;
}