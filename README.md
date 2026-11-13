# Daytona USA Recompiled

***ROLLING START!!***

Static recompilation of **Daytona USA (XBLA)** for modern PCs built using [ReXGlue](https://github.com/rexglue/rexglue-sdk).

Created by Doomaholic.

> [!IMPORTANT]
> This repository does not include any game assets. You must provide a legally owned copy of the game to play.

### STFS Package Details

```
File:    58410B1D\000D0000\80B8DCD51DE8B34C1513FFB1C66F3BE73B74823958
Size:    240058368
SHA-256: db2381451a15a4e537154712213a0309e9ddc33d20bdc03421d80c9939893cef
```

## Getting Started

### Installation

1. Confirm your package file is valid by verifying the hash value matches the one above.
2. Download the latest release and extract it into a folder.
3. Using [XBLA-Extract](https://github.com/ryzendew/XBLA-Extract), extract the package file into a folder named `assets` alongside the game executable.
4. Run `Daytona.exe`.

### Controls

An XInput gamepad is recommended and will work out of the box.

If you would prefer to play with a keyboard, do the following:

1. Press <kbd>F4</kbd> to open the settings dialog.
2. Enable `hid.mnk_mode`.
3. Set up your desired key binds.
4. Click "Save to config".

### Achievements

Achievements are tracked and they can be viewed by pressing <kbd>F7</kbd> while the game is open.

### Display Resolution

The game renders at a native resolution of 1080p. If your display supports higher resolutions, add the following options to your config file:

#### 1440p

```
[ui]
resolution = '1440p'

[gpu]
resolution_scale_x = 2
resolution_scale_y = 2
```

#### 2160p

```
[ui]
resolution = '2160p'

[gpu]
resolution_scale_x = 3
resolution_scale_y = 3
```

### Aspect Ratio

Support for ultrawide displays is experimental, expect some graphical glitches. To enable it, specify the aspect ratio and a matching resolution in your config file:

```
[ui]
aspect_ratio = '21:9'
resolution = '2520x1080'
```

## Building

1. Install the [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk/wiki/Getting-Started).
2. Clone the repository.
3. Extract the package file into a folder named `assets` and verify that it contains `default.xex`.
4. Run the following commands based on your platform.

> [!NOTE]
> You may need to run the first command again once the code generation step has been completed.

### Windows

```
cmake --preset win-amd64
cmake --build --preset win-amd64-release
```

### Linux

```
cmake --preset linux-amd64
cmake --build --preset linux-amd64-release
```
