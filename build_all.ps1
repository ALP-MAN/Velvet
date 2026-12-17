$ErrorActionPreference = "Stop"
if ($env:Path -notlike "*C:\Program Files\LLVM\bin*") {
    $env:Path += ";C:\Program Files\LLVM\bin"
}

$COMMON = @("kernel\main.c", "kernel\vpk_loader.c", "kernel\diego_core.c", "kernel\setup_ui.c", "kernel\kadikoy_ui.c", "kernel\fb.c", "kernel\font.c", "gfx\gfx_engine.c")

Write-Host "[1/4] x86_64 (UEFI) derleniyor..." -ForegroundColor Cyan
clang --target=x86_64-unknown-windows -ffreestanding -fno-stack-protector -mno-red-zone -O2 -nostdlib "-Wl,-entry:efi_main" "-Wl,-subsystem:efi_application" arch\x86_64\boot_uefi.c $COMMON -o velvet-x86_64.efi
if ($LASTEXITCODE -ne 0) { throw "x86_64 derleme hatasi!" }

Write-Host "[2/4] IA_32 (Pentium 4 / Multiboot) derleniyor..." -ForegroundColor Cyan
clang --target=i386-unknown-none-elf -march=pentium4 -mno-sse3 -fuse-ld=lld -ffreestanding -fno-stack-protector -fno-pic -O2 -T arch\ia32\linker.ld -nostdlib arch\ia32\boot.S arch\ia32\hal_ia32.c $COMMON -o velvet-ia32.elf
if ($LASTEXITCODE -ne 0) { throw "IA_32 derleme hatasi!" }

Write-Host "[3/4] ARMv7 (32-bit ARM) derleniyor..." -ForegroundColor Cyan
clang --target=armv7-unknown-none-eabi -mcpu=cortex-a15 -mfloat-abi=soft -fuse-ld=lld -ffreestanding -fno-stack-protector -fno-pic -O2 -T arch\armv7\linker.ld -nostdlib arch\armv7\boot.S arch\armv7\hal_armv7.c $COMMON -o velvet-armv7.elf
if ($LASTEXITCODE -ne 0) { throw "ARMv7 derleme hatasi!" }

Write-Host "[4/4] ARM64 (AArch64) derleniyor..." -ForegroundColor Cyan
clang --target=aarch64-unknown-none-elf -fuse-ld=lld -ffreestanding -fno-stack-protector -fno-pic -O2 -T arch\aarch64\linker.ld -nostdlib arch\aarch64\boot.S arch\aarch64\hal_aarch64.c $COMMON -o velvet-aarch64.elf
if ($LASTEXITCODE -ne 0) { throw "ARM64 derleme hatasi!" }

Write-Host "
BASARILI: 4 mimarinin cekirdek imajlari hazir!" -ForegroundColor Green
Get-ChildItem velvet-*.efi, velvet-*.elf | Select-Object Name, Length, LastWriteTime



