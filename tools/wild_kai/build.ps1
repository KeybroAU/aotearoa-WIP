<#
Builds @KeybrosWildKai on a Windows PC with DayZ Tools installed. Every folder in KeybrosWildKai
that has a config.cpp becomes its own .pbo in the one mod.

    powershell -ExecutionPolicy Bypass -File build.ps1 -Out E:\keybros_test
    powershell -ExecutionPolicy Bypass -File build.ps1 -Out E:\keybros_test -Key "C:\path\Keybro.biprivatekey"

Turns the .png textures into .paa, binarizes the models and packs the mod. Without -Key it is left
unsigned, which is fine on a server with verifySignatures = 0.
#>
param(
	[Parameter(Mandatory = $true)][string]$Out,
	[string]$Key = "",
	[string]$Tools = "",
	[string]$Vanilla = ""
)
$ErrorActionPreference = "Stop"
$name = "KeybrosWildKai"
$repo = (Resolve-Path "$PSScriptRoot\..\..").Path
$source = Join-Path $repo $name
if (-not $Tools) { $Tools = "${env:ProgramFiles(x86)}\Steam\steamapps\common\DayZ Tools" }

$toPaa = "$Tools\Bin\ImageToPAA\ImageToPAA.exe"
$binarize = "$Tools\Bin\Binarize\binarize.exe"
$cfgConvert = "$Tools\Bin\CfgConvert\CfgConvert.exe"
$signTool = "$Tools\Bin\DsUtils\DSSignFile.exe"
foreach ($exe in $toPaa, $binarize, $cfgConvert) {
	if (-not (Test-Path $exe)) { throw "Can't find $exe. Pass -Tools with your DayZ Tools folder." }
}
# The models use vanilla materials, and binarize bakes them in, so it has to find them.
# -Vanilla is the folder that holds DayZ's unpacked DZ folder. Without it: P:, then the project
# drive folder from the DayZ Tools settings.
if (-not $Vanilla) {
	$settings = Get-Content "$Tools\settings.ini" -ErrorAction SilentlyContinue
	$project = $settings | Where-Object { $_ -match '^path=' } | ForEach-Object { $_.Substring(5) }
	$Vanilla = @("P:\") + $project | Where-Object { Test-Path "$_\DZ\data\data\penetration\wood.rvmat" } | Select-Object -First 1
	if (-not $Vanilla) { throw "Can't find the unpacked DZ folder. Pass -Vanilla with the folder that holds it." }
}

$latin = [Text.Encoding]::GetEncoding(28591)
$packs = Get-ChildItem $source -Directory | Where-Object { Test-Path "$($_.FullName)\config.cpp" }
if (-not $packs) { throw "Nothing to pack in $source" }

# Everything is made in a scratch folder, so the repository stays as it is.
$work = Join-Path $Out "_build_$name"
$bin = Join-Path $work "bin"
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory -Force $bin | Out-Null
Copy-Item $source "$work\$name" -Recurse

function Write-Pbo($folder, $prefix, $pbo) {
	$skip = '$PBOPREFIX$', "README.md", "include.txt", "model.cfg"
	$files = Get-ChildItem $folder -Recurse -File | Where-Object { $skip -notcontains $_.Name -and $_.FullName -notlike "$folder\Server_Files\*" } |
		ForEach-Object { [pscustomobject]@{ Name = $_.FullName.Substring($folder.Length + 1); Path = $_.FullName; Size = $_.Length } } | Sort-Object Name
	$stream = New-Object IO.MemoryStream
	$w = New-Object IO.BinaryWriter($stream)
	$text = { param($s) $w.Write($latin.GetBytes($s)); $w.Write([byte]0) }
	$numbers = { param($values) foreach ($v in $values) { $w.Write([uint32]$v) } }
	& $text ""; & $numbers (0x56657273, 0, 0, 0, 0)
	& $text "prefix"; & $text $prefix; & $text ""
	foreach ($f in $files) { & $text $f.Name; & $numbers (0, 0, 0, 0, $f.Size) }
	& $text ""; & $numbers (0, 0, 0, 0, 0)
	foreach ($f in $files) { $w.Write([IO.File]::ReadAllBytes($f.Path)) }
	$w.Flush()
	$body = $stream.ToArray()
	$hash = [Security.Cryptography.SHA1]::Create().ComputeHash($body)
	$o = [IO.File]::Create($pbo)
	$o.Write($body, 0, $body.Length); $o.WriteByte(0); $o.Write($hash, 0, 20); $o.Close()
}

# Check every pack before replacing the last finished mod.
foreach ($pack in $packs) {
	$stage = "$work\$name\$($pack.Name)"
	Write-Host "$($pack.Name): textures"
	foreach ($png in Get-ChildItem $stage -Recurse -Filter *.png) {
		$paa = [IO.Path]::ChangeExtension($png.FullName, ".paa")
		& $toPaa $png.FullName $paa | Out-Null
		if (-not (Test-Path $paa)) { throw "ImageToPAA made nothing from $($png.Name)" }
		Remove-Item $png.FullName
	}

	Write-Host "$($pack.Name): models"
	$models = @(Get-ChildItem "$stage\data" -Filter *.p3d)
	foreach ($p3d in $models) {
		$found = [regex]::Matches($latin.GetString([IO.File]::ReadAllBytes($p3d.FullName)), '(?i)dz\\[ -~]+?\.rvmat')
		foreach ($file in $found | ForEach-Object { $_.Value.ToLower() } | Select-Object -Unique) {
			foreach ($part in $file, [IO.Path]::ChangeExtension($file, ".bisurf")) {
				if (Test-Path "$Vanilla\$part") {
					New-Item -ItemType Directory -Force (Split-Path "$work\$part") | Out-Null
					Copy-Item "$Vanilla\$part" "$work\$part" -Force
				} elseif ($part -eq $file) { throw "$($p3d.Name) needs $file, which isn't in $Vanilla" }
			}
		}
	}
	$made = "$bin\$name\$($pack.Name)\data"
	$log = "$work\binarize_$($pack.Name).log"
	New-Item -ItemType Directory -Force $made | Out-Null
	Push-Location $work
	& $binarize "-targetBonesInterval=56" "-maxProcesses=4" "-always" "-silent" "-addon=$work" "-textures=$work\tex" "-binpath=$Tools\Bin\Binarize" "$stage\data" $made "*.p3d" | Out-File $log
	Pop-Location
	if (Select-String -Path $log -Pattern "not loaded" -Quiet) { throw "binarize could not load a material. See $log" }
	foreach ($p3d in $models) {
		$built = Join-Path $made $p3d.Name
		if (-not (Test-Path $built)) { throw "$($p3d.Name) was not binarized. See $log" }
		if ($latin.GetString([IO.File]::ReadAllBytes($built)[0..3]) -ne "ODOL") { throw "$($p3d.Name) is not a binarized model" }
		Copy-Item $built $p3d.FullName -Force
	}

	Write-Host "$($pack.Name): config"
	& $cfgConvert -bin -dst "$stage\config.bin" "$stage\config.cpp" | Out-Null
	if (-not (Test-Path "$stage\config.bin")) { throw "$($pack.Name)\config.cpp has an error" }
	Remove-Item "$stage\config.cpp"
}

Write-Host "Packing"
$mod = Join-Path $Out "@$name"
if (Test-Path $mod) { Remove-Item $mod -Recurse -Force }
New-Item -ItemType Directory -Force "$mod\addons", "$mod\keys", "$mod\Server_Files" | Out-Null
foreach ($pack in $packs) {
	$stage = "$work\$name\$($pack.Name)"
	$prefix = (Get-Content -Raw -LiteralPath "$($pack.FullName)\`$PBOPREFIX`$").Trim()
	$pbo = "$mod\addons\${name}_$($pack.Name).pbo"
	Write-Pbo $stage $prefix $pbo
	if (Test-Path "$stage\Server_Files") { Copy-Item "$stage\Server_Files\*" "$mod\Server_Files" -Recurse }
	if ($Key) {
		& $signTool $Key $pbo
		if (-not (Test-Path "$pbo.*.bisign")) { throw "Signing failed" }
	}
}
if ($Key) { Copy-Item ([IO.Path]::ChangeExtension($Key, ".bikey")) "$mod\keys" }
Copy-Item "$source\mod.cpp" $mod
Write-Host "Done: $mod"
