$srcDir = ".\drivers\hp_15_bs0xx"
$outVpk = ".\drivers\velvet-hp15-bs0xx-drivers-1.0.0.vpk"

$manifest = [System.IO.File]::ReadAllBytes("$srcDir\manifest.json")
$cfg      = [System.IO.File]::ReadAllBytes("$srcDir\drivers.cfg")

$payload  = New-Object byte[] ($manifest.Length + $cfg.Length + 1)
[Array]::Copy($manifest, 0, $payload, 0, $manifest.Length)
$payload[$manifest.Length] = 0x0A
[Array]::Copy($cfg, 0, $payload, $manifest.Length + 1, $cfg.Length)

# VPK1 Header (Magic + Payload Length)
$magic = [System.Text.Encoding]::ASCII.GetBytes("VPK1")
$lenBytes = [System.BitConverter]::GetBytes([uint32]$payload.Length)

$fs = [System.IO.File]::Create($outVpk)
$fs.Write($magic, 0, 4)
$fs.Write($lenBytes, 0, 4)
$fs.Write($payload, 0, $payload.Length)
$fs.Close()

Write-Host "[BASARILI] Paket olusturuldu: $outVpk ($($payload.Length) bayt payload)" -ForegroundColor Green
