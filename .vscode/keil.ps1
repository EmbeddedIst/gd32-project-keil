param(
    [ValidateSet('build','rebuild','flash','debug')][string]$Action = 'build',
    [string]$UV4 = 'C:\Users\angcyo\AppData\Local\Keil_v5\UV4\UV4.exe',
    [string]$Project = '',   # empty: first *.uvprojx in the workspace
    [string]$Target = ''     # empty: last used target
)
$root = Split-Path $PSScriptRoot -Parent
if (-not $Project) {
    $Project = Get-ChildItem $root -Recurse -Filter *.uvprojx | Select-Object -First 1 -ExpandProperty FullName
}
if (-not $Project) { Write-Host 'error: no .uvprojx found'; exit 1 }
$Project = (Resolve-Path $Project).Path
if (-not (Test-Path $UV4)) { Write-Host "error: UV4 not found: $UV4"; exit 1 }

# debug: incremental build first, then open uVision in debug mode (GUI stays open)
if ($Action -eq 'debug') {
    & $PSCommandPath -Action build -UV4 $UV4 -Project $Project -Target $Target
    if ($LASTEXITCODE -ne 0) { exit 1 }
    $line = "-d `"$Project`""
    if ($Target) { $line += " -t `"$Target`"" }
    Write-Host "UV4 $line"
    Start-Process $UV4 -ArgumentList $line
    exit 0
}

$dir  = Split-Path $Project -Parent
$log  = Join-Path $PSScriptRoot "$Action.log"
$flag = @{ build = '-b'; rebuild = '-r'; flash = '-f' }[$Action]
Remove-Item $log -ErrorAction SilentlyContinue

$line = "$flag `"$Project`" -j0 -o `"$log`""
if ($Target) { $line += " -t `"$Target`"" }
Write-Host "UV4 $line"
$p = Start-Process $UV4 -ArgumentList $line -Wait -PassThru

# turn relative source paths into absolute ones so VS Code can jump to them
if (Test-Path $log) {
    Get-Content $log | ForEach-Object {
        if ($_ -match '^(?<f>[^\(\":]+\.(c|cpp|h|hpp|s))(?<rest>\(\d+.*)$') {
            $rest = $Matches.rest
            [IO.Path]::GetFullPath([IO.Path]::Combine($dir, $Matches.f)) + $rest
        } else { $_ }
    }
}
Write-Host "exit code: $($p.ExitCode)"
if ($p.ExitCode -ge 2) { exit 1 } else { exit 0 }