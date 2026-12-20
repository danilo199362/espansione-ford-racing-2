## Upgrading from an earlier release

**Keep both previous installers. You need them to uninstall the versions you have installed.** Close Ford Racing 2 and back up your saved games, `FR2Mod/Config.ini` and `Expansion.ini` before updating.

1. **Remove the old expansion first.** Run its original installer and choose **Uninstall**. [Download the Expansion 2.1 installer](https://github.com/danilo199362/espansione-ford-racing-2/releases/download/v2.1/Installa-FR2-Espansione-DLL-2.1.exe).
2. **Remove the old mod next.** Run its original installer and choose **Uninstall**. [Download the public Patch 25.1 installer](https://github.com/danilo199362/mod-ford-racing-2/releases/download/v25.1/Installa-FR2-DLL-25.1-Pubblica.exe).
3. **Install public Patch 25.3** using the new patch installer.
4. **Install Expansion 2.8.9** using the new expansion installer. Select your patched FR2 folder and your local FR3 folder.

If you have a different version, use the installer that matches it. Skip the expansion steps if you only use the mod. On a clean installation, start at step 3. Use matching versions on every LAN PC.

## Changes since 2.1

- Restored the proportions, wheel placement and collision dimensions of imported cars. Revised steering and suspension, fixed the RS200 driver's arm clipping through the body and reduced gear hunting on the Capri Mk I.
- Tuned 22 imported cars individually using Ford Racing 3 data within Ford Racing 2 class limits. Updated the gauges on imported cars.
- Relay now offers selectable lap counts and more variety among replacement cars. The LAN host sets the lap count.
- Imported tracks use the original Ford Racing 3 surface friction and drag data. The original Ford Racing 2 tracks retain their grip.
- Improved scenery visibility in Colonial Run and Asuka Battle, fixed dry-road spray and improved City Highway lighting in both directions. Added snowfall to Logging Company.
- Turbo now shows 18 longer, faster streaks around the view while keeping the road ahead clear. Boost power and duration are unchanged.

Public installations default to telemetry off.

## Downloads and source

For new installations, always use the [latest public patch](https://github.com/danilo199362/mod-ford-racing-2/releases/latest) and, if desired, the [latest expansion](https://github.com/danilo199362/espansione-ford-racing-2/releases/latest).

Under **Assets**, choose the English installer to play. To reproduce this release, extract **Source code (zip)** and run `.\Compila.ps1 -Verifica` in PowerShell from the extracted folder. See the [installation and build guide](https://github.com/danilo199362/espansione-ford-racing-2/blob/v2.8.9/INSTALL_EN.txt).

Installer SHA-256 `667b77a066de99c02316a62b8dbf596c363fec36ede36ea0cbd9c7613ee0879c`
