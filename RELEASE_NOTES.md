# Ford Racing 2 - Expansion v3.1.98

## Changes since 3.1.95

- In **Overtake**, traffic now targets 80% of your reference speed, down from 92%. The minimum cap remains 18 km/h. The change applies to Ford Collection and Ford Challenge.
- In **Drift**, all 12 off-road tracks in both directions give you 2:30 and a 9,900-point target on Hard and Super Hard. Easy keeps its target. Medium uses an intermediate target. Both give you at least 2:30.
- In solo Drift, reach the target and cross the finish line before time expires. Scores above 9,900 still count. In split screen and LAN, the timer resets each lap. A late lap scores zero and the race continues.
- Optional local telemetry records player and AI speed, acceleration, position, difficulty and power in Standard Race, Duel, Drafting, Elimination and Relay. With `Telemetry=1` under `[Expansion]` in `Expansion.ini`, F9 marks an instant in the CSV under `FR2Mod/Telemetry`. Updating preserves your setting.

## Installation

Close Ford Racing 2 (PC 2004). Install the patch first, then run the expansion installer in the same folder. Keep `FR2-Backup-Expansion`. For a new installation or when prompted, select your local Ford Racing 3 folder containing `fr3.exe`. Update every LAN computer.

[Public Patch 26.02](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v26.02) → [Expansion 3.1.98](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.1.98) → [Ford Challenge 0.8.40](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.40)

## Downloads and source

- `Installa-FR2-Espansione-DLL-3.1.98.exe` is the installer.
- `FR2-Expansion-DLL-3.1.98.zip` includes the installer, guides, build scripts and full source.
- [Browse the source for v3.1.98](https://github.com/danilo199362/espansione-ford-racing-2/tree/v3.1.98/Sorgenti). Run `.\Compila.ps1 -Verifica` in PowerShell with Python 3.12 x64. See [build instructions](README.md) for prerequisites. The build compares its output with `Riferimento.sha256`.
