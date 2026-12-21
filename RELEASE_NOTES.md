# Expansion 3.1

Changes since the previous public release, 3.0.8.

## Turbo mode

- **Hold to boost.** Each driver starts each lap with 20 seconds of Turbo. Hold the assigned button to use it and release it to stop boosting immediately. You can save the remaining time for another straight. Starting a new lap refills the reserve to 20 seconds.
- **Shorter gauge.** A single bar in the upper left shows 16 marks. Each mark represents 1.25 seconds. The forward and chase cameras show the same reserve.
- **Bot drivers.** Bots use the same reserve and can release and reapply Turbo. They favour straights, ease off in tight turns or under heavy deceleration, and try to save some boost for later in the lap.

These changes apply to single-player, split-screen and LAN Turbo races. Each driver has an independent reserve.

## Install or update

Use [Public Patch 25.94](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v25.94) on Ford Racing 2 for PC (2004). To update from Expansion 3.0.8 or 3.0.9, close the game, run **Installa-FR2-Espansione-DLL-3.1.exe** from **Assets**, select the folder containing `fr2.exe` and choose **Install / Update**. Keep the existing expansion installed and leave `FR2-Backup-Expansion` in place. For a first installation, also select your Ford Racing 3 folder. Use the same patch and expansion versions on every LAN PC.

**Installer SHA-256** `19e6c7321ccfbb313b2661f175f9ff0f882ab890853e6cd8a4f27fa004199e3b`

To rebuild the installer, extract **Source code (zip)** and run `.\Compila.ps1 -Verifica` in PowerShell. [Installation and build guide](https://github.com/danilo199362/espansione-ford-racing-2/blob/v3.1/INSTALL_EN.txt)
