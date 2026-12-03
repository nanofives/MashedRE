import json, subprocess

# display_state: verbatim from verify/refrefresh_20261203/ref_arms.py @ 86b6a187b (0x00911f80, FUN_004c7a70, follows the display
# attached at boot, ORACLE-ALLOWED-SET-62)
DISPLAY_PS = (
    "Add-Type -AssemblyName System.Windows.Forms; "
    "$s = [System.Windows.Forms.Screen]::AllScreens | ForEach-Object { \"$($_.DeviceName) primary=$($_.Primary) "
    "$($_.Bounds.Width)x$($_.Bounds.Height)@$($_.Bounds.X),$($_.Bounds.Y) bpp=$($_.BitsPerPixel)\" }; "
    "$m = Get-CimInstance Win32_DesktopMonitor | ForEach-Object { \"$($_.Name) | $($_.PNPDeviceID) | $($_.Status)\" }; "
    "$v = Get-CimInstance Win32_VideoController | ForEach-Object { \"$($_.Name) | $($_.CurrentHorizontalResolution)x"
    "$($_.CurrentVerticalResolution)@$($_.CurrentRefreshRate)Hz bpp=$($_.CurrentBitsPerPixel) | $($_.Status)\" }; "
    "$p = Get-PnpDevice -Class Monitor -PresentOnly -ErrorAction SilentlyContinue | ForEach-Object { \"$($_.FriendlyName) | $($_.InstanceId) | $($_.Status)\" }; "
    "@{screens=@($s); desktop_monitors=@($m); video=@($v); pnp_monitors=@($p)} | ConvertTo-Json -Depth 3")


def display_state():
    r = subprocess.run(["pwsh", "-NoProfile", "-Command", DISPLAY_PS], capture_output=True, text=True)
    try:
        return json.loads(r.stdout)
    except ValueError:
        return {"error": (r.stdout + r.stderr)[-400:]}


