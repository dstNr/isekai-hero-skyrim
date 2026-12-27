# Pack the mod as a mod-manager-ready 7z (data-relative layout).
# Run after build.bat. The ESP is taken from the repo copy (plugin/), which is
# the ESL-flagged, FormID-compacted build — see the git history for how it was made.

# -Version overrides the archive name only (nothing inside the mod carries it).
# Use it for test builds — "0.6.1-soundfix" — so a released archive is never
# overwritten by a work-in-progress one of the same name.
param([string]$Version = "2.0.0")

$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
$version = $Version

$stage = Join-Path $root "build\package"
$dist = Join-Path $root "dist"
$archive = Join-Path $dist "IsekaiHero-v$version.7z"
# The True PBR set is a download of its own: it is larger than the rest of the mod together
# and does nothing without PGPatcher and Community Shaders.
$pbrStage = Join-Path $root "build\package-pbr"
$pbrArchive = Join-Path $dist "IsekaiHero-TruePBR-v$version.7z"

foreach ($s in $stage, $pbrStage) {
    if (Test-Path $s) { Remove-Item $s -Recurse -Force }
    New-Item -ItemType Directory -Force $s | Out-Null
}
New-Item -ItemType Directory -Force $dist | Out-Null

# --- plugin (ESL-flagged .esp) ---
Copy-Item (Join-Path $root "plugin\IsekaiHero.esp") $stage

# --- SKSE plugin ---
# The .pdb is intentionally NOT shipped: it embeds the full source build paths
# (C:\Users\<real name>\...) in hundreds of records, which would make the author's
# real name public. Crash Logger then prints raw offsets for our frames instead of
# symbols — an acceptable trade for not leaking the name. The .pdb is still built
# and kept locally (build.bat deploys it to the game folder) for the author's own
# crash analysis.
$plugins = Join-Path $stage "SKSE\Plugins"
New-Item -ItemType Directory -Force $plugins | Out-Null
$stagedDll = Join-Path $plugins "IsekaiHeroSKSE.dll"
Copy-Item (Join-Path $root "build\IsekaiHeroSKSE.dll") $stagedDll

# --- privacy: scrub the developer's real name from the DLL ---
# The compiler bakes absolute source paths (__FILE__ / std::source_location, used by
# the logger and asserts) into the binary. Some come from our own sources, others
# from the CommonLibSSE static lib vcpkg built under the user folder — the latter are
# already compiled in, so no build flag can reach them. Both spell out
# C:\Users\<real name>\... . We overwrite the name in place with an equal-length
# neutral token, so byte offsets are untouched and the PE stays valid (Windows does
# not verify a DLL's PE checksum). Run on the STAGED copy only; the local build keeps
# its real paths for the author's own debugging.
# The name to scrub is derived from the machine at run time and never written down
# here. This file lives in git: hardcoding the string would publish exactly what the
# whole exercise exists to keep out of the world, and it would only work on one
# machine. ISEKAIHERO_SCRUB_NAME overrides it where the user folder is not the name
# (a build server, a renamed profile).
$secret = if ($env:ISEKAIHERO_SCRUB_NAME) {
    $env:ISEKAIHERO_SCRUB_NAME
} else {
    Split-Path $env:USERPROFILE -Leaf
}
if ([string]::IsNullOrWhiteSpace($secret) -or $secret.Length -lt 4) {
    throw "Privacy: cannot determine the name to scrub. Set ISEKAIHERO_SCRUB_NAME."
}
# Equal length, byte for byte, so offsets and the PE stay valid whatever the name is.
$cover = ("isekai-hero-" + ("x" * 128)).Substring(0, $secret.Length)
$bytes = [System.IO.File]::ReadAllBytes($stagedDll)
$find  = [System.Text.Encoding]::ASCII.GetBytes($secret)
$repl  = [System.Text.Encoding]::ASCII.GetBytes($cover)
$hits = 0
for ($i = 0; $i -le $bytes.Length - $find.Length; $i++) {
    $match = $true
    for ($j = 0; $j -lt $find.Length; $j++) {
        if ($bytes[$i + $j] -ne $find[$j]) { $match = $false; break }
    }
    if ($match) {
        [System.Array]::Copy($repl, 0, $bytes, $i, $repl.Length)
        $hits++
        $i += $find.Length - 1
    }
}
[System.IO.File]::WriteAllBytes($stagedDll, $bytes)
Write-Host "Name scrub: replaced $hits occurrence(s) in the DLL."

# --- licence ---
Copy-Item (Join-Path $root "LICENSE") $stage

# --- optional settings ini (ships with defaults; safe to delete in-game) ---
# Also the FOMOD's "Standard" preset, so a manual install and the recommended
# installer choice land on byte-identical files.
Copy-Item (Join-Path $root "IsekaiHero.ini") $plugins

# --- the English language template, where a translation starts (Loc.cpp reads lang\<code>.txt) ---
$lang = Join-Path $plugins "IsekaiHero\lang"
New-Item -ItemType Directory -Force $lang | Out-Null
Copy-Item (Join-Path $root "lang\template.txt") $lang

# --- the shop goods from other mods, as an installer option (Shop.cpp reads shop\*.txt) ---
$shop = Join-Path $plugins "IsekaiHero\shop"
New-Item -ItemType Directory -Force $shop | Out-Null
Copy-Item (Join-Path $root "shop\mod-goods.txt") $shop

# --- FOMOD installer, and the ini presets it chooses between ---
# Regenerated here rather than trusted from the repo: the presets are derived from
# IsekaiHero.ini, and shipping a stale copy would hand players settings that no longer
# match the file they were generated from.
& node (Join-Path $root "tools\make-fomod.mjs")
if ($LASTEXITCODE -ne 0) { throw "FOMOD generation failed." }
Copy-Item (Join-Path $root "fomod") $stage -Recurse
Copy-Item (Join-Path $root "fomod-presets") $stage -Recurse

# --- MCM definition, as an installer option ---
# The menu itself; MCM Helper writes the player's answers to Data\MCM\Settings, which is
# not ours to ship. Staged even when the option goes unticked: the installer decides.
$mcmCfg = Join-Path $stage "MCM\Config\IsekaiHero"
New-Item -ItemType Directory -Force $mcmCfg | Out-Null
Copy-Item (Join-Path $root "mcm-patch\MCM\Config\IsekaiHero\*") $mcmCfg

# The one compiled script the mod ships, and only with this option. MCM Helper requires a
# script of the mod's own on the config quest; this one is an empty subclass of
# MCM_ConfigBase and exists solely so the menu registers. Source in mcm-patch\Source.
$mcmScripts = Join-Path $stage "Scripts"
New-Item -ItemType Directory -Force $mcmScripts | Out-Null
Copy-Item (Join-Path $root "mcm-patch\Scripts\IsekaiHeroMCM.pex") $mcmScripts

# --- Papyrus API: IsekaiHeroCraft (the natives live in the DLL) ---
# Always installed (requiredInstallFiles), unlike the MCM script above. The .pex binds the
# natives for other mods' scripts; the .psc ships so a patch author can compile against
# it. Run tools/pex-scrub.mjs on the .pex after every recompile.
Copy-Item (Join-Path $root "papyrus-api\Scripts\IsekaiHeroCraft.pex") $mcmScripts
$apiSource = Join-Path $stage "Source\Scripts"
New-Item -ItemType Directory -Force $apiSource | Out-Null
Copy-Item (Join-Path $root "papyrus-api\Source\Scripts\IsekaiHeroCraft.psc") $apiSource

# --- Magelight UI pages and icons ---
# The interface is a set of HTML pages that Magelight UI loads from
# Data\Magelight\IsekaiHero\: the two pages, their shared theme and script, the
# per-screen scripts, and the icons the pages reference as "icons/<name>". version.js is
# generated by the build (build\generated) and tells the pages which build they belong to.
$pages = Join-Path $stage "Magelight\IsekaiHero"
New-Item -ItemType Directory -Force $pages | Out-Null
foreach ($f in "system.html", "hud.html", "theme.css", "common.js") {
    Copy-Item (Join-Path $root "magelight\IsekaiHero\$f") $pages
}
$screens = Join-Path $pages "screens"
New-Item -ItemType Directory -Force $screens | Out-Null
Copy-Item (Join-Path $root "magelight\IsekaiHero\screens\*.js") $screens
$versionJs = Join-Path $root "build\generated\version.js"
if (-not (Test-Path $versionJs)) { throw "build\generated\version.js is missing - build the plugin first." }
Copy-Item $versionJs $pages
$icons = Join-Path $pages "icons"
New-Item -ItemType Directory -Force $icons | Out-Null
Copy-Item (Join-Path $root "icons\*.png") $icons

# --- weapon assets ---
# Loose files, not a BSA: the plugin is ESL-flagged and the archive would need its own
# name registered in the INI. The mesh's texture slots name these exact paths, and a
# missing texture is not an error in Skyrim -- it is a purple sword.
Copy-Item (Join-Path $root "meshes") $stage -Recurse
Copy-Item (Join-Path $root "textures") $stage -Recurse
New-Item -ItemType Directory -Force (Join-Path $pbrStage "textures") | Out-Null
Move-Item (Join-Path $stage "textures\pbr") (Join-Path $pbrStage "textures")

# --- Light Placer (optional): a warm-white light on Divine Judgment's blade shader (EFSH 0xD92).
# Without Light Placer the file is simply never read.
Copy-Item (Join-Path $root "LightPlacer") $stage -Recurse

# --- Particle lights (optional): Phoenix Heart's heart and flames as lights, in Open Shaders only.
Copy-Item (Join-Path $root "ParticleLights") $stage -Recurse

# --- True PBR (own archive): tells PGPatcher which of our textures have a PBR set
# (textures\pbr\isekai). It must travel with those textures: alone it would point PGPatcher
# at files the player does not have.
Copy-Item (Join-Path $root "PBRNifPatcher") $pbrStage -Recurse
Copy-Item (Join-Path $root "LICENSE") $pbrStage

# --- BodySlide (optional): slider sets of the armour for 3BA, the vanilla male body and HIMBO.
# Without BodySlide the files are never read and the built meshes under meshes\ are used.
Copy-Item (Join-Path $root "CalienteTools") $stage -Recurse

# --- Enchantment Art Extender (optional): Divine Judgment's flames, one mesh per weapon type.
# Without EAE the file is never read and the blade keeps only its crack membrane.
$eae = Join-Path $plugins "EnchantmentArtExtender"
New-Item -ItemType Directory -Force $eae | Out-Null
Copy-Item (Join-Path $root "EnchantmentArtExtender\IsekaiHero.json") $eae

# --- sounds (only the four the mod actually plays) ---
$sound = Join-Path $stage "Sound\fx\isekai"
New-Item -ItemType Directory -Force $sound | Out-Null
foreach ($wav in "Cinematic_6_1.wav", "Cinematic_7_2.wav", "Modern_2_2.wav", "Modern_5_2.wav") {
    Copy-Item (Join-Path $root "sounds\$wav") $sound
}
# The System's voice: every variant the voice SNDRs list (tools/check.mjs checks they exist).
$voice = Join-Path $sound "voice"
New-Item -ItemType Directory -Force $voice | Out-Null
Copy-Item (Join-Path $root "sounds\voice\*.wav") $voice

# --- privacy gate: nothing leaves this folder with the author's name in it ---
# This used to check the DLL only, which is how v0.5.0 shipped a 130 MB .pdb with the
# name in thousands of records: the scrub ran, reported "clean", and never looked at the
# file next to it. The check now walks everything that is about to be packed, so it
# cannot be outgrown by adding a file to the archive.
# Searched as Latin-1 text (one character per byte), once as ASCII and once as UTF-16: a
# byte loop in PowerShell takes hours over the armour's gigabytes.
$latin1 = [System.Text.Encoding]::GetEncoding(28591)
$wide = $latin1.GetString([System.Text.Encoding]::Unicode.GetBytes($secret))
$leaks = @()
$staged = @(Get-ChildItem $stage, $pbrStage -Recurse -File)
foreach ($f in $staged) {
    $text = $latin1.GetString([System.IO.File]::ReadAllBytes($f.FullName))
    foreach ($needle in $secret, $wide) {
        if ($text.IndexOf($needle, [System.StringComparison]::OrdinalIgnoreCase) -ge 0) {
            $leaks += $f.FullName
            break
        }
    }
}
if ($leaks.Count -gt 0) {
    throw "Privacy gate: '$secret' is still present in:`n  " + ($leaks -join "`n  ")
}
Write-Host "Privacy gate: $($staged.Count) staged file(s) checked, all clean."

# --- pack ---
foreach ($p in @($stage, $archive), @($pbrStage, $pbrArchive)) {
    if (Test-Path $p[1]) { Remove-Item $p[1] -Force }
    & "C:\Program Files\7-Zip\7z.exe" a -t7z -mx=7 $p[1] (Join-Path $p[0] "*") | Select-Object -Last 2
    if ($LASTEXITCODE -ne 0) { throw "7-Zip failed on $($p[1])." }
}

Write-Host ""
Write-Host "PACKAGE_OK -> $archive"
Write-Host "PACKAGE_OK -> $pbrArchive"
