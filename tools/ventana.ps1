# Captura solo la ventana del proceso indicado, sin traerla al frente
param([int]$Id,[string]$Salida)
Add-Type -AssemblyName System.Drawing
Add-Type 'using System;using System.Runtime.InteropServices;public struct RR{public int l,t,r,b;}public class WW{[DllImport("user32.dll")]public static extern bool GetWindowRect(IntPtr h,out RR r);[DllImport("user32.dll")]public static extern bool PrintWindow(IntPtr h,IntPtr d,uint f);}'
$p=Get-Process -Id $Id; $r=New-Object RR; [WW]::GetWindowRect($p.MainWindowHandle,[ref]$r)|Out-Null
$b=New-Object Drawing.Bitmap ($r.r-$r.l),($r.b-$r.t); $g=[Drawing.Graphics]::FromImage($b); $d=$g.GetHdc(); [WW]::PrintWindow($p.MainWindowHandle,$d,2)|Out-Null; $g.ReleaseHdc($d); $b.Save($Salida)
