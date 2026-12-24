# run_tests.ps1 - automatic round-trip test (compress -> decompress -> compare)
# Usage (from this folder):
#   .\run_tests.ps1 -Exe ..\build\DSA_HuffmanApplication.exe
param([Parameter(Mandatory = $true)][string]$Exe)

$Exe  = (Resolve-Path $Exe).Path
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$work = Join-Path $here "work"

if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

$pass = 0
$fail = 0
"{0,-6} {1,-28} {2,9} {3,9}" -f "Result", "File", "Original", ".com"
"-" * 56

foreach ($f in Get-ChildItem (Join-Path $here "samples") -File) {
    $copy = Join-Path $work $f.Name
    Copy-Item $f.FullName $copy
    $origHash = (Get-FileHash $copy -Algorithm SHA256).Hash

    & $Exe -c $copy | Out-Null
    $okC = ($LASTEXITCODE -eq 0)
    $comSize = -1
    if (Test-Path "$copy.com") { $comSize = (Get-Item "$copy.com").Length }

    Remove-Item $copy                      # so the decompressor must recreate it
    & $Exe -d "$copy.com" | Out-Null
    $okD = ($LASTEXITCODE -eq 0)

    $same = (Test-Path $copy) -and ((Get-FileHash $copy -Algorithm SHA256).Hash -eq $origHash)

    if ($okC -and $okD -and $same) { $pass++; $r = "PASS" } else { $fail++; $r = "FAIL" }
    "{0,-6} {1,-28} {2,9} {3,9}" -f $r, $f.Name, $f.Length, $comSize
}

""
"Passed: $pass   Failed: $fail"
