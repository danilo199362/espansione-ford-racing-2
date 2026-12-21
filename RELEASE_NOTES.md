# Expansion 3.0.8

Changes since **2.8.9**, the previous public release.

## Relay

- **Race length and opponents.** Single player supports **2–9 laps** and **1–7 opponents**. The finish and reserve-car spawns follow the selected lap count, including LAN races shorter or longer than three laps. A nine-lap race has eight exchanges per driver.
- **Same vehicles.** Every driver receives the same model for a given exchange. The starting car counts towards the rotation. The game uses the other eligible cars in the class before repeating a model.
- **Mixed vehicles.** Each driver gets a shuffled rotation for the race. The game spreads models across the grid and avoids recent repeats when the class and available model slots permit.
- **Paint colours.** Initial bot grids and reserve cars use available colours. Drivers sharing a model get different paints where possible, including on later exchanges. Each ghost keeps its colour at handover. Single-colour cars remain eligible. The number of loaded paint variants can be smaller than the garage selection.
- **Stock Cars.** The host's selected class applies to human drivers, bots and every reserve car. Drivers can choose their own colour. Use Patch 25.94 for the matching LAN car-selection menu.
- **Ghost movement and exchanges.** The ghost follows the racing line, banks with the road and slows for corners. Its maximum speed is **120 km/h**. The automatic exchange takes **30 seconds** without drafting, or **3 seconds** in a sustained full slipstream. This applies in single player, split-screen and LAN.
- **Finding the reserve car.** The yellow target arrow has thicker lines and is visible in the forward camera as well as the chase view.
- **Camera and instruments after a swap.** Camera switching recovers across the vehicle roster in solo and LAN Relay, including the 2005 Mustang GT, 1948 F-1, Indigo Concept and FR100 Concept. The dashboard switches to the active car's gauge, including exchanges between older and newer off-road models.

## Imported vehicles

- **Wheel rims.** All **24 imported models** use their Ford Racing 3 wheel geometry and textures, including the Model T and Model A. Moving wheels keep the spoke design and finish seen at rest.
- **Tyre contact.** The visual correction uses the animated wheel hubs and standing tyre profiles, with the **Route 50 starting grid** as its reference. It addresses floating wheels, tyres sunk into the asphalt and uneven front-to-rear contact. The adjustment affects rendering only.
- **Front lights.** Headlight glows align with the visible lenses, including on the Model A, Classic, Off-road and Performance imports. The Mustang GT-R Concept's four recessed lights received a separate adjustment. The GT70 uses its raised headlight positions.
- **Rear lights.** Brake lights follow the lamp surfaces. White reversing lights work on the 17 equipped imports. The Capri Mk III and SVT Lightning Concept recover missing fixed rear-lamp sections.
- **Dashboards.** The 2003 FR100 Concept uses the modern instruments, with a 7,000 rpm redline and 8,000 rpm scale. The 1973 Escort RS2000 and 1985 RS200 use the 1948 F-1-style instruments with their respective 7,000 and 8,000 rpm scales.
- **Exhaust flames.** Effects follow the active model's exhaust outlets after Relay exchanges. Corrections cover the Ford GT, GT90, FR200, Indigo Concept, Air Force Reserve Focus and side-exit Mustang GT-R. Misplaced effects inherited from donor cars were removed. Human-driven cars show a flame on a high-rpm upshift and up to three on a high-rpm lift during deceleration. In LAN the driver's PC sends the animation phase to the other players.

## Tracks, HUD and replays

- **The Railroad.** The outside barrier and grass corner are protected in both directions where wheel contact could cause a black screen and loss of control. On imported tracks the game can return a car with invalid movement to its last valid track progress.
- **Traffic cones.** Cones on the three Colonial Run circuits and City Highway use FR2 cone collisions in both directions, including multiplayer.
- **Turbo HUD.** Both charge bars appear in the upper left in the forward and chase cameras, including when empty.
- **Single-player replays.** Relay, Turbo and Overtake retain the race inputs and mode-specific events for playback, including Relay reserves, car changes and ghost trajectories.

## Install or update

Use [Public Patch 25.94](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v25.94) on Ford Racing 2 PC (2004). The minimum supported base is 25.86 or a later compatible patch. Close the game and run **`Installa-FR2-Espansione-DLL-3.0.8.exe`** from **Assets**. Select the FR2 folder containing `fr2.exe`. For a first installation or an upgrade from 2.8.9, also select your local Ford Racing 3 folder containing `DATA` and `SND`.

Choose **Install / Update** and keep `FR2-Backup-Expansion` in place. The direct upgrade from **25.3 + 2.8.9** to **25.94 + 3.0.8** was tested with both configuration files preserved. Use matching versions on every LAN PC.

**Installer SHA-256** `cff022cff6f4d2d75c0e512bbcba67f443b33e2535a41a4cdbdf1481df65c4f2`

Download **Source code (zip)** from this release and run `.\Compila.ps1 -Verifica` to rebuild and compare the files. [Installation and build guide](https://github.com/danilo199362/espansione-ford-racing-2/blob/v3.0.8/INSTALL_EN.txt)
