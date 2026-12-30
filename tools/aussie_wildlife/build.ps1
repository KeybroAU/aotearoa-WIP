<#
Builds @KeybrosAussieWildlife on a Windows PC with DayZ Tools installed.

    powershell -ExecutionPolicy Bypass -File build.ps1 -Out E:\keybros_test
    powershell -ExecutionPolicy Bypass -File build.ps1 -Out E:\keybros_test -Key "C:\path\Keybro.biprivatekey"

Turns the .png textures into .paa, binarizes the models so they get their skeletons, and packs the
mod. Without -Key it is left unsigned, which is fine on a server with verifySignatures = 0.
#>
param(
	[Parameter(Mandatory = $true)][string]$Out,
	[string]$Key = "",
	[string]$Tools = "",
	[string]$Vanilla = ""
)
$ErrorActionPreference = "Stop"
$name = "KeybrosAussieWildlife"
$repo = (Resolve-Path "$PSScriptRoot\..\..").Path
$source = Join-Path $repo $name
$steam = "${env:ProgramFiles(x86)}\Steam\steamapps\common"
if (-not $Tools) { $Tools = "$steam\DayZ Tools" }

$toPaa = "$Tools\Bin\ImageToPAA\ImageToPAA.exe"
$binarize = "$Tools\Bin\Binarize\binarize.exe"
$cfgConvert = "$Tools\Bin\CfgConvert\CfgConvert.exe"
$signTool = "$Tools\Bin\DsUtils\DSSignFile.exe"
foreach ($exe in $toPaa, $binarize, $cfgConvert) {
	if (-not (Test-Path $exe)) { throw "Can't find $exe. Pass -Tools with your DayZ Tools folder." }
}

# Everything is made in a scratch folder, so the repository stays as it is.
$work = Join-Path $Out "_build_$name"
$stage = Join-Path $work $name
$bin = Join-Path $work "bin\$name"
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory -Force $work, $bin | Out-Null
Copy-Item $source $stage -Recurse

Write-Host "Textures"
foreach ($png in Get-ChildItem $stage -Recurse -Filter *.png) {
	$paa = [IO.Path]::ChangeExtension($png.FullName, ".paa")
	& $toPaa $png.FullName $paa | Out-Null
	if (-not (Test-Path $paa)) { throw "ImageToPAA made nothing from $($png.Name)" }
	Remove-Item $png.FullName
}

Write-Host "Models"
# The models use these vanilla materials, and binarize bakes them in, so it has to find them.
# -Vanilla is the folder that holds DayZ's unpacked DZ folder. Without it: P:, then the project
# drive folder from the DayZ Tools settings.
if (-not $Vanilla) {
	$settings = Get-Content "$Tools\settings.ini" -ErrorAction SilentlyContinue
	$project = $settings | Where-Object { $_ -match '^path=' } | ForEach-Object { $_.Substring(5) }
	$Vanilla = @("P:\") + $project | Where-Object { Test-Path "$_\DZ\data\data\penetration\meatbones.rvmat" } | Select-Object -First 1
	if (-not $Vanilla) { throw "Can't find the unpacked DZ folder. Pass -Vanilla with the folder that holds it." }
}
foreach ($file in "dz\animals\sus_scrofa\data\wild_boar_fur_sh.rvmat", "dz\data\data\penetration\meatbones.rvmat", "dz\data\data\penetration\meatbones.bisurf") {
	New-Item -ItemType Directory -Force (Split-Path "$work\$file") | Out-Null
	Copy-Item "$Vanilla\$file" "$work\$file"
}
Push-Location $work
& $binarize "-targetBonesInterval=56" "-maxProcesses=4" "-always" "-silent" "-addon=$work" "-textures=$work\tex" "-binpath=$Tools\Bin\Binarize" "$stage\data" "$bin\data" "*.p3d" | Out-File "$work\binarize.log"
Pop-Location
if (Select-String -Path "$work\binarize.log" -Pattern "not loaded" -Quiet) { throw "binarize could not load a material. See $work\binarize.log" }
foreach ($p3d in Get-ChildItem "$stage\data" -Filter *.p3d) {
	$built = Join-Path "$bin\data" $p3d.Name
	if (-not (Test-Path $built)) { throw "$($p3d.Name) was not binarized. See $work\binarize.log" }
	$head = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($built)[0..3])
	if ($head -ne "ODOL") { throw "$($p3d.Name) is not a binarized model" }
	Copy-Item $built $p3d.FullName -Force
}
Remove-Item "$stage\data\model.cfg"

Write-Host "Animations"
# The drop bear moves like the fox, with its claw swipe (made by swipe.py) in place of the fox's jump.
$fox = Get-Content -Raw "$Vanilla\DZ\animals\animations\!graph_files\AmbientLife\VulpesVulpes_Skeleton.asi"
$jump = '(Line "Default\.Normal\.jump_run_H110_L350" \{\s*Resource )"[^"]*"'
if ([regex]::Matches($fox, $jump).Count -ne 1) { throw "The fox's animation list has changed: can't find its jump" }
$fox = [regex]::Replace($fox, $jump, '$1"KeybrosAussieWildlife/anim/dropbear_swipe.anm"')
[IO.File]::WriteAllText("$stage\anim\dropbear.asi", $fox)

Write-Host "Config"
& $cfgConvert -bin -dst "$stage\config.bin" "$stage\config.cpp" | Out-Null
if (-not (Test-Path "$stage\config.bin")) { throw "config.cpp has an error" }
Remove-Item "$stage\config.cpp"

Write-Host "Packing"
$mod = Join-Path $Out "@$name"
if (Test-Path $mod) { Remove-Item $mod -Recurse -Force }
New-Item -ItemType Directory -Force "$mod\addons", "$mod\keys" | Out-Null
$pbo = "$mod\addons\$name.pbo"
$skip = '$PBOPREFIX$', "include.txt", "mod.cpp", "README.md"
$files = Get-ChildItem $stage -Recurse -File | Where-Object { $skip -notcontains $_.Name -and $_.FullName -notlike "$stage\Server_Files\*" } |
	ForEach-Object { [pscustomobject]@{ Name = $_.FullName.Substring($stage.Length + 1); Path = $_.FullName } } | Sort-Object Name
$latin = [Text.Encoding]::GetEncoding(28591)
$stream = New-Object IO.MemoryStream
$w = New-Object IO.BinaryWriter($stream)
function Text($s) { $w.Write($latin.GetBytes($s)); $w.Write([byte]0) }
function Numbers($values) { foreach ($v in $values) { $w.Write([uint32]$v) } }
Text ""; Numbers 0x56657273, 0, 0, 0, 0
Text "prefix"; Text $name; Text ""
foreach ($f in $files) { Text $f.Name; Numbers 0, 0, 0, 0, (Get-Item $f.Path).Length }
Text ""; Numbers 0, 0, 0, 0, 0
foreach ($f in $files) { $w.Write([IO.File]::ReadAllBytes($f.Path)) }
$w.Flush()
$body = $stream.ToArray()
$hash = [Security.Cryptography.SHA1]::Create().ComputeHash($body)
$o = [IO.File]::Create($pbo)
$o.Write($body, 0, $body.Length); $o.WriteByte(0); $o.Write($hash, 0, 20); $o.Close()

Copy-Item "$source\mod.cpp" $mod
Copy-Item "$source\Server_Files" $mod -Recurse
if ($Key) {
	& $signTool $Key $pbo
	if (-not (Test-Path "$pbo.*.bisign")) { throw "Signing failed" }
	Copy-Item ([IO.Path]::ChangeExtension($Key, ".bikey")) "$mod\keys"
}
Write-Host "Done: $mod"
