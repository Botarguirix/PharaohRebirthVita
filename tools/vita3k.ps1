# Arranca un VPK en Vita3K con almacen y configuracion propios (work/vita3k), captura su ventana y lo cierra.
param([string]$Vpk,[string]$TitleId,[string]$Carpeta,[string]$Motor="Vulkan",[int]$Segundos=25,[string]$Salida='work/vita3k.png',[string]$Datos='',
 [string]$Emulador="$PWD/work/vita3k/emulador",[string]$Perfil="$env:APPDATA/Vita3K/Vita3K")
$raiz=(Get-Location).Path; $alm="$raiz/work/vita3k/almacen"
New-Item -ItemType Directory -Force "$alm/ux0/data/$Carpeta","$alm/ur0/data" | Out-Null
foreach($d in 'vs0','os0','sa0','pd0'){ if((Test-Path "$Perfil/$d") -and !(Test-Path "$alm/$d")){ Copy-Item "$Perfil/$d" $alm -Recurse } }
Copy-Item "$Perfil/ur0/data/libshacccg.suprx" "$alm/ur0/data/" -Force
$cfg=(Get-Content "$Emulador/config.yml" -Raw) -replace '(?m)^pref-path:.*$',"pref-path: $($alm -replace '/','\')\" -replace '(?m)^show-welcome:.*$','show-welcome: false' -replace '(?m)^discord-rich-presence:.*$','discord-rich-presence: false' -replace "(?m)^backend-renderer:.*`$","backend-renderer: $Motor"
# con mapeo de memoria este emulador se queda parado en el segundo cuadro
$cfg=$cfg -replace '(?m)^memory-mapping:.*$','memory-mapping: disabled' -replace '(?m)^disable-surface-sync:.*$','disable-surface-sync: false'
# V3K_AJUSTES='texture-cache=false,...' cambia ajustes sueltos del emulador
foreach($a in ($env:V3K_AJUSTES -split ',')){ if($a){ $k,$v=$a -split '=',2; $cfg=$cfg -replace "(?m)^$k`:.*$","$k`: $v" } }
[IO.File]::WriteAllText("$raiz/work/vita3k/config.yml",$cfg)
if($Datos -and !(Test-Path "$alm/ux0/data/$Carpeta/data.win")){ Copy-Item $Datos "$alm/ux0/data/$Carpeta/data.win" }
Remove-Item "$alm/ux0/data/$Carpeta/registro.txt" -ErrorAction SilentlyContinue
$p=Start-Process "$Emulador/Vita3K.exe" -PassThru -WorkingDirectory "$raiz/work/vita3k" -RedirectStandardOutput "$raiz/work/vita3k/salida.log" -RedirectStandardError "$raiz/work/vita3k/error.log" -ArgumentList @('--frontend','sdl','--load-config','--keep-config','--config-location',"`"$raiz/work/vita3k/config.yml`"","`"$raiz/$Vpk`"")
for($q=0;$q -lt $Segundos -and !$p.HasExited;$q++){ Start-Sleep 1; if($env:V3K_VENTANA -and (($env:V3K_VENTANA -split ',') -contains "$q")){ & "$raiz/tools/ventana.ps1" -Id $p.Id -Salida "$raiz/work/fotos/ven_$q.png" }; if(Select-String -Path "$alm/ux0/data/$Carpeta/registro.txt" -Pattern '\[fin\]|falta usagi' -Quiet -ErrorAction SilentlyContinue){ break } }
$p.Refresh(); "vivo: $(!$p.HasExited)  ventana: $($p.MainWindowTitle)"
if(!$p.HasExited){ Stop-Process -Id $p.Id -Force }
Get-Content "$alm/ux0/data/$Carpeta/registro.txt" -ErrorAction SilentlyContinue | Select-Object -Last 40
