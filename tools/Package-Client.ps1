param([string]$Tag = '')
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Push-Location (Join-Path $PSScriptRoot '..')
try {
    $package = Get-Content lip.toml -Raw -Encoding UTF8
    $manifest = Get-Content bin/Altematica/manifest.json -Raw -Encoding UTF8 | ConvertFrom-Json
    $version = [regex]::Match($package, '(?m)^version = "([^"]+)"').Groups[1].Value
    if ($version -notmatch '^\d+\.\d+\.\d+$' -or $version -ne $manifest.version -or
        $manifest.platform -ne 'client' -or $manifest.entry -ne 'Altematica.dll' -or $manifest.name -ne 'Altematica') {
        throw 'Mismatched client version or manifest'
    }
    if ($Tag -and $Tag -cne "v$version") {throw 'Release tag does not match manifest'}
    $settings = Get-Content .xmake/windows/x64/xmake.conf -Raw
    foreach ($option in 'mode = "release"','target_type = "client"','native_placement_qa = false','waterlogged_geometry_probe = false') {
        if (!$settings.Contains($option)) {throw "Missing release setting $option"}
    }
    $sha = git rev-parse HEAD
    $changes = git status --porcelain
    if (!$sha -or $LASTEXITCODE -or $changes) {throw 'Package from a clean source commit'}
    $compiler = (& clang-cl --version | Select-Object -First 1)
    $out = New-Item -ItemType Directory -Force -Path "dist/v$version"
    $deps = 'third-party-sources-26.60-reviewed.zip'
    $depPath = "build/rc7-deps/$deps"
    if (!(Test-Path -LiteralPath $depPath)) {
        gh release download v26.60.0-sync-v1-rc.6 --repo rometet/Altematica -p $deps -D build/rc7-deps
        if ($LASTEXITCODE) {throw 'Dependency source download failed'}
    }
    if ((Get-FileHash $depPath).Hash -ne '263fdee1ac799ec3e3f1454998942b0863bdae696dbdf52688cacc0daf3eb1c8') {
        throw 'Dependency source checksum mismatch'
    }
    Copy-Item -LiteralPath $depPath -Destination $out.FullName
    $source = "Altematica-source-v$version.zip"
    git archive --format=zip --prefix=Altematica/ --output="$out/$source" HEAD
    if ($LASTEXITCODE) {throw 'Source archive failed'}
    $files = [ordered]@{}
    foreach ($name in 'Altematica.dll','manifest.json','LICENSE.imgui.txt','config.default.json') {
        $files[$name] = "bin/Altematica/$name"
    }
    foreach ($name in 'LICENSE','THIRD_PARTY_NOTICES.md','README.md','CHANGELOG.md') {
        $files[$name] = $name
    }
    foreach ($name in (git ls-files licenses docs/images/logo.png docs/images/alderwick.png docs/images/alderwick-hud.png docs/README.md docs/UNRELEASED_JA.md docs/CLIENT_CHECKS_JA.md docs/README_EN.md docs/README_JA.md docs/README_ZH_CN.md docs/LHoloSync.md docs/OPERATION_GUIDE_JA.md SOURCE_BUILD.md DEVELOPMENT.md)) { $files[$name] = $name }
    if (!$files.Contains('licenses/LeviLamina/COPYING')) {throw 'Missing license inventory'}
    if ((Get-FileHash $files['config.default.json']).Hash -ne (Get-FileHash config.default.json).Hash -or
        (Get-FileHash $files['Altematica.dll']).Hash -ne (Get-FileHash build/windows/x64/release/Altematica.dll).Hash) {
        throw 'Stale mod packer output'
    }
    $hashes = [ordered]@{}
    foreach ($locale in 'jp','en','upgrade') {
        $folder = 'Altematica'
        $client = "Altematica-client-windows-x64-$locale.zip"
        if ($locale -eq 'upgrade') {
            # A different mod ID prevents LeviLauncher from replacing the old profile before startup.
            $folder = 'AltematicaUpgrade'
            $manifest.name = $folder
            $files['manifest.json'] = 'build/upgrade-manifest.json'
            $manifest | ConvertTo-Json -Depth 16 | Set-Content $files['manifest.json'] -Encoding utf8NoBOM
        } elseif (!$package.Contains("/$client")) {throw "Missing lip asset $client"}
        $language = if ($locale -ne 'en') {'ja_JP'} else {'en_US'}
        $defaults = Get-Content config.default.json -Raw -Encoding UTF8
        $defaults = $defaults.Replace('"language": "ja_JP"', ('"language": "' + $language + '"'))
        if (($defaults | ConvertFrom-Json).language -cne $language) {throw 'Invalid first-run language'}
        $files['config.default.json'] = "build/default-$locale.json"
        [IO.File]::WriteAllText((Join-Path $PWD $files['config.default.json']), $defaults)
        $stream = [IO.File]::Open("$out/$client",[IO.FileMode]::Create)
        try {
            $zip = [IO.Compression.ZipArchive]::new($stream,[IO.Compression.ZipArchiveMode]::Create)
            try {
                foreach ($entry in $files.GetEnumerator()) {
                    [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,(Resolve-Path $entry.Value).Path,"$folder/$($entry.Key)")
                }
            } finally { $zip.Dispose() }
        } finally { $stream.Dispose() }
        $hashes[$locale] = (Get-FileHash "$out/$client").Hash
    }
    $info = [ordered]@{
        version=$version; source_commit=$sha; compiler=$compiler; minecraft='1.26.60.05'
        levilamina='26.60.8'; bedrockdata='v26.60.5-client.16'; target='windows-x64-release-client'
        native_placement_qa=$false; waterlogged_geometry_probe=$false
        dll_sha256=(Get-FileHash $files['Altematica.dll']).Hash
        client_sha256=$hashes
        source_sha256=(Get-FileHash "$out/$source").Hash
        dependencies_sha256=(Get-FileHash "$out/$deps").Hash
    }
    $info | ConvertTo-Json | Set-Content "$out/Altematica-BUILD_INFO.json" -Encoding utf8NoBOM
    $info
} finally { Pop-Location }
