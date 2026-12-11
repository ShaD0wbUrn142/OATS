# OATS
Oliver's Amazing ToolS

## About

A personal command-line utility written in C. Currently only supports modifying windows wallpaper.

## TODO

- Think about upgrading from SystemParametersInfoW to IDesktopWallpaper. As it gives you more control over wallpaper customizability with setting different monitors to different wallpapers.
  - However, I own only one monitor and this is just for me to learn C and use, so it's not the biggest prio :)
- Commands:
  - system info
  - version
  - brightness?
  - accessbility settings
  - other windows settings 🤷
  - pbpaste/pbcopy clones
  - awake, keep monitor from sleeping for n h/m/s
  - ...
- Make this readme better
- Add a how to use page for if people want to use this
 
## NEXT UP

### Brightness
Implementing these first:
External Monitor (DDC/CI)
Software / Fallback Dimming

These after the others are done, since these are pointless on my monitor only. But still a nice to implement.
Laptop (WMI)
WinRT (BrightnessOverride)

Example flags:
monitor-brightness [command] [options]
m-bright [command] [options]
brightness [command] [options]

## NOTE THE BELOW WERE IDEAS GEN BY AI, I WILL NOT IMPLEMENT THEM ALL, JUST WANT SOME IDEAS
General options
-v, --verbose — Verbose output.
-q, --quiet — Suppress informational output.
--debug — Enable diagnostic output.
--json — Output results as JSON.
--backend — Select backend: auto, ddcci, wmi, winrt, gamma.
--list-backends — List available backends.
--detect — Detect compatible displays and backends.

Display selection
--display — Select display by index.
--display-name — Select display by name.
--display-id — Select display by identifier.
--all — Apply operation to all compatible displays.
--primary — Select primary display.
--list-displays — List connected displays.

3. Backend 1: Win32 DDC/CI
Brightness options
--brightness — Set brightness percentage.
--get-brightness — Retrieve current brightness.
--min-brightness — Display minimum supported brightness.
--max-brightness — Display maximum supported brightness.
--brightness-step — Specify adjustment step.
--increase — Increase brightness.
--decrease — Decrease brightness.
--reset — Restore configured default brightness.

DDC/CI-specific options
--ddcci — Explicitly select DDC/CI.
--ddcci-check — Check DDC/CI compatibility.
--ddcci-detect — Detect physical monitors.
--ddcci-read — Read monitor capabilities.
--ddcci-write — Enable brightness writes.
--ddcci-verify — Verify brightness after setting.
--physical-monitor — Select physical monitor handle index.
--mccs-version — Display detected MCCS version.
--vcp-code — Select VCP control code.
--ddcci-timeout — Set DDC/CI communication timeout.
--ddcci-retries — Set communication retry count.

4. Backend 2: WMI
WMI options
--wmi — Select WMI backend.
--wmi-detect — Detect WMI brightness support.
--wmi-list — List WMI-compatible displays.
--wmi-get — Retrieve current brightness.
--wmi-set — Set brightness.
--wmi-methods — Display available brightness methods.
--wmi-validate — Validate WMI compatibility.
--wmi-timeout — Set WMI operation timeout.
--wmi-namespace — Specify WMI namespace.
--wmi-instance — Select WMI display instance.

Brightness options
--brightness — Set brightness percentage.
--increase — Increase brightness.
--decrease — Decrease brightness.
--brightness-step — Specify adjustment step.
--min-brightness — Display minimum supported brightness.
--max-brightness — Display maximum supported brightness.

Note: WMI brightness control and external monitor brightness control are different mechanisms.

5. Backend 3: WinRT BrightnessOverride
WinRT options
--winrt — Select WinRT backend.
--winrt-detect — Check WinRT availability.
--winrt-get — Get current override information.
--winrt-set — Set override brightness.
--winrt-start — Start brightness override.
--winrt-stop — Stop brightness override.
--winrt-active — Check whether override is active.
--winrt-default — Use default system display.
--winrt-current-view — Use current application view.
--winrt-scope — Select override scope.
--winrt-restore — Restore normal display behavior.

Override options
--brightness — Set override brightness.
--override — Enable override.
--no-override — Disable override.
--override-percentage — Set override percentage.
--override-mode — Select override behavior.

Note: BrightnessOverride isn't a general-purpose replacement for DDC/CI. Its availability and behavior depend on the Windows application context and display hardware.

6. Backend 4: GPU Gamma Dimming
Gamma options
--gamma — Select gamma backend.
--gamma-set — Set gamma value.
--gamma-reset — Restore default gamma ramp.
--gamma-get — Retrieve available gamma information.
--gamma-red — Set red channel.
--gamma-green — Set green channel.
--gamma-blue — Set blue channel.
--gamma-all — Apply adjustment to all channels.
--gamma-raw — Accept raw gamma ramp values.
--gamma-linear — Use linear adjustment.
--gamma-verify — Verify applied gamma ramp.

Dimming options
--dim — Set dimming percentage.
--dim-step — Set dimming adjustment step.
--dim-increase — Increase screen brightness.
--dim-decrease — Decrease screen brightness.
--dim-reset — Reset software dimming.
--dim-strength — Specify dimming strength.
--preserve-colors — Attempt to preserve color balance.
--preserve-contrast — Attempt to preserve contrast.
