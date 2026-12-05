#requires -Version 5.1

[CmdletBinding()]
param(
    [string]$ArchivePath = ''
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

if ($env:OS -ne 'Windows_NT') {
    throw 'envy-ast currently runs only on Windows x64. Use a Windows GitHub Actions runner.'
}

function Split-CommandLine {
    param([Parameter(Mandatory = $true)][string]$Text)

    if (-not ('EnvyAstAction.NativeMethods' -as [type])) {
        $signature = @'
[DllImport("shell32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern IntPtr CommandLineToArgvW(string lpCmdLine, out int pNumArgs);
[DllImport("kernel32.dll")]
public static extern IntPtr LocalFree(IntPtr hMem);
'@
        Add-Type -Namespace 'EnvyAstAction' -Name 'NativeMethods' -MemberDefinition $signature
    }

    $native = 'EnvyAstAction.NativeMethods' -as [type]
    $count = 0
    $pointer = $native::CommandLineToArgvW($Text, [ref]$count)
    if ($pointer -eq [IntPtr]::Zero) {
        throw 'Could not parse the args input.'
    }

    try {
        $arguments = @()
        for ($index = 0; $index -lt $count; ++$index) {
            $item = [Runtime.InteropServices.Marshal]::ReadIntPtr($pointer, $index * [IntPtr]::Size)
            $arguments += [Runtime.InteropServices.Marshal]::PtrToStringUni($item)
        }
        return $arguments
    }
    finally {
        $native::LocalFree($pointer) | Out-Null
    }
}

function Set-ActionOutput {
    param(
        [Parameter(Mandatory = $true)][string]$Name,
        [Parameter(Mandatory = $true)][string]$Value
    )

    if ($env:GITHUB_OUTPUT) {
        [IO.File]::AppendAllText(
            $env:GITHUB_OUTPUT,
            "$Name=$Value`n",
            (New-Object Text.UTF8Encoding($false)))
    }
}

foreach ($name in @('INPUT_VERSION', 'INPUT_COMPILE_DB', 'INPUT_FORMAT', 'INPUT_OUT')) {
    $value = [Environment]::GetEnvironmentVariable($name)
    if ([string]::IsNullOrWhiteSpace($value)) {
        throw "Required action input is empty: $name"
    }
}

$version = $env:INPUT_VERSION
if ($version -notmatch '^[0-9]+\.[0-9]+\.[0-9]+$') {
    throw "version must be a three-part product version, for example 1.0.0; got '$version'."
}

$compileDatabase = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($env:INPUT_COMPILE_DB)
if (-not (Test-Path -LiteralPath $compileDatabase -PathType Leaf)) {
    throw "Compilation database not found: $compileDatabase"
}

$format = $env:INPUT_FORMAT
$reportDirectory = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($env:INPUT_OUT)
$runnerTemp = $env:RUNNER_TEMP
if ([string]::IsNullOrWhiteSpace($runnerTemp)) {
    $runnerTemp = [IO.Path]::GetTempPath()
}

$packageName = "envy-ast-$version-windows-x64"
$installRoot = Join-Path $runnerTemp "envy-ast-action/$version"
$cli = Join-Path $installRoot 'envy-ast.exe'

if (-not (Test-Path -LiteralPath $cli -PathType Leaf)) {
    if (Test-Path -LiteralPath $installRoot) {
        Remove-Item -LiteralPath $installRoot -Recurse -Force
    }
    New-Item -ItemType Directory -Path (Split-Path -Parent $installRoot) -Force | Out-Null

    $archive = Join-Path $runnerTemp "$packageName-$PID.zip"
    $checksum = "$archive.sha256"

    if ([string]::IsNullOrWhiteSpace($ArchivePath)) {
        $base = "https://github.com/ragjarik/envy-ast/releases/download/v$version/$packageName.zip"
        Invoke-WebRequest -Uri $base -OutFile $archive -UseBasicParsing -Headers @{ 'User-Agent' = 'envy-ast-action' }
        Invoke-WebRequest -Uri "$base.sha256" -OutFile $checksum -UseBasicParsing -Headers @{ 'User-Agent' = 'envy-ast-action' }
    }
    else {
        $archive = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($ArchivePath)
        $checksum = "$archive.sha256"
        if (-not (Test-Path -LiteralPath $archive -PathType Leaf)) {
            throw "Release archive not found: $archive"
        }
        if (-not (Test-Path -LiteralPath $checksum -PathType Leaf)) {
            throw "Release checksum not found: $checksum"
        }
    }

    $expected = [regex]::Match((Get-Content -LiteralPath $checksum -Raw), '^([0-9a-fA-F]{64})\s+')
    if (-not $expected.Success) {
        throw "Invalid SHA-256 file: $checksum"
    }
    $actual = (Get-FileHash -LiteralPath $archive -Algorithm SHA256).Hash
    if ($actual -ine $expected.Groups[1].Value) {
        throw "SHA-256 mismatch for $archive"
    }

    $extracted = Join-Path $runnerTemp "envy-ast-action/extract-$PID"
    if (Test-Path -LiteralPath $extracted) {
        Remove-Item -LiteralPath $extracted -Recurse -Force
    }
    Expand-Archive -LiteralPath $archive -DestinationPath $extracted -Force
    if (-not (Test-Path -LiteralPath (Join-Path $extracted 'envy-ast.exe') -PathType Leaf)) {
        throw "The release archive does not contain envy-ast.exe at its root."
    }

    Move-Item -LiteralPath $extracted -Destination $installRoot
}

$extra = @()
if (-not [string]::IsNullOrWhiteSpace($env:INPUT_ARGS)) {
    $extra = @(Split-CommandLine $env:INPUT_ARGS)
}

& $cli analyse "--compile-db=$compileDatabase" "--format=$format" "--out=$reportDirectory" @extra
$code = $LASTEXITCODE

Set-ActionOutput 'exit-code' ([string]$code)
Set-ActionOutput 'report-dir' $reportDirectory

exit $code
