#requires -Version 5.1

[CmdletBinding()]
param(
    [ValidateSet('Release', 'RelWithDebInfo')]
    [string]$Configuration = 'Release',

    [switch]$SkipTests
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

if ($env:OS -ne 'Windows_NT') {
    throw 'This packaging script must run on Windows.'
}

function Invoke-Checked {
    param(
        [Parameter(Mandatory = $true)][string]$File,
        [Parameter(Mandatory = $true)][string[]]$Arguments
    )

    & $File @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$File exited with code $LASTEXITCODE."
    }
}

function Copy-Directory {
    param(
        [Parameter(Mandatory = $true)][string]$Source,
        [Parameter(Mandatory = $true)][string]$Destination
    )

    if (-not (Test-Path -LiteralPath $Source -PathType Container)) {
        throw "Required directory not found: $Source"
    }

    New-Item -ItemType Directory -Path $Destination -Force | Out-Null
    Copy-Item -Path (Join-Path $Source '*') -Destination $Destination -Recurse -Force
}

$repoRoot = Split-Path -Parent $PSScriptRoot
$cliLists = Join-Path $repoRoot 'Development/cli/CMakeLists.txt'
$project = [regex]::Match(
    (Get-Content -LiteralPath $cliLists -Raw),
    '(?ms)\bproject\s*\(\s*envy-ast\s+VERSION\s+([0-9]+\.[0-9]+\.[0-9]+)')

if (-not $project.Success) {
    throw "Could not read the product version from $cliLists"
}

$version = $project.Groups[1].Value
$packageName = "envy-ast-$version-windows-x64"
$releaseRoot = Join-Path $PSScriptRoot 'windows'
$stage = Join-Path $releaseRoot $packageName
$archive = Join-Path $releaseRoot "$packageName.zip"
$cliBuild = Join-Path $repoRoot 'Development/cli/build/windows'
$guiBuild = Join-Path $repoRoot 'Development/gui/build/windows'
$cli = Join-Path $cliBuild 'envy-ast.exe'
$ui = Join-Path $guiBuild 'envy-ast-ui.exe'
$cmake = (Get-Command cmake -ErrorAction Stop).Source
$ctest = (Get-Command ctest -ErrorAction Stop).Source

Invoke-Checked $cmake @('-S', (Join-Path $repoRoot 'Development/cli'), '-B', (Join-Path $repoRoot 'Development/cli/out'))
Invoke-Checked $cmake @('--build', (Join-Path $repoRoot 'Development/cli/out'), '--config', $Configuration, '--parallel')

if (-not $SkipTests) {
    Invoke-Checked $ctest @('--test-dir', (Join-Path $repoRoot 'Development/cli/out'), '-C', $Configuration, '--output-on-failure')
}

Invoke-Checked $cmake @('-S', (Join-Path $repoRoot 'Development/gui'), '-B', (Join-Path $repoRoot 'Development/gui/out'))
Invoke-Checked $cmake @('--build', (Join-Path $repoRoot 'Development/gui/out'), '--config', $Configuration, '--parallel')

$buildInfo = (& $cli --version | Out-String)
if ($buildInfo -notmatch "(?m)^envy-ast $([regex]::Escape($version))\r?$") {
    throw "The CLI does not report the expected version $version."
}

$clang = [regex]::Match($buildInfo, '(?m)^Clang/LLVM ([0-9]+)\.')
if (-not $clang.Success) {
    throw 'Could not determine the Clang resource directory version from envy-ast --version.'
}

$resourceSource = Join-Path $repoRoot "Development/third_party/clang/lib/clang/$($clang.Groups[1].Value)"
if (-not (Test-Path -LiteralPath (Join-Path $resourceSource 'include/stdarg.h') -PathType Leaf)) {
    throw "Clang resource headers not found under $resourceSource"
}

New-Item -ItemType Directory -Path $releaseRoot -Force | Out-Null
if (Test-Path -LiteralPath $stage) {
    Remove-Item -LiteralPath $stage -Recurse -Force
}
if (Test-Path -LiteralPath $archive) {
    Remove-Item -LiteralPath $archive -Force
}
if (Test-Path -LiteralPath "$archive.sha256") {
    Remove-Item -LiteralPath "$archive.sha256" -Force
}

New-Item -ItemType Directory -Path $stage -Force | Out-Null

foreach ($file in @($cli, $ui, (Join-Path $repoRoot 'Docs/Rules/rules.json'), (Join-Path $repoRoot 'Docs/Rules/rules_cpp.json'))) {
    if (-not (Test-Path -LiteralPath $file -PathType Leaf)) {
        throw "Required file not found: $file"
    }
    Copy-Item -LiteralPath $file -Destination $stage -Force
}

Copy-Directory (Join-Path $cliBuild 'fonts') (Join-Path $stage 'fonts')
Copy-Directory (Join-Path $repoRoot 'Docs/Profiles') (Join-Path $stage 'profiles')
Copy-Directory $resourceSource (Join-Path $stage 'resource')
Copy-Directory (Join-Path $PSScriptRoot 'notices') (Join-Path $stage 'notices')

foreach ($name in @('LICENSE', 'NOTICE', 'README.md')) {
    Copy-Item -LiteralPath (Join-Path $repoRoot $name) -Destination $stage -Force
}

Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $archive -CompressionLevel Optimal

$hash = Get-FileHash -LiteralPath $archive -Algorithm SHA256
$checksum = "$($hash.Hash.ToLowerInvariant())  $([IO.Path]::GetFileName($archive))"
[IO.File]::WriteAllLines("$archive.sha256", @($checksum), (New-Object Text.UTF8Encoding($false)))

[pscustomobject]@{
    Version = $version
    Configuration = $Configuration
    Stage = $stage
    Archive = $archive
    SHA256 = "$archive.sha256"
}
