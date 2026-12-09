# World Snooker Championship 2005 Widescreen Fix v1.0.0

Made by Tiger Fury

Includes the tested revision 3 plugin. The tester confirmed correct aiming and mouse alignment at every resolution they tried. Available resolutions depend on the graphics driver.

Close the game and copy WSC2005Widescreen.asi, d3d8.dll and d3d8.ini beside wsc2005.exe. Back up any existing d3d8 loader first. Launch with your working SafeDiscShim launcher and original disc, then select your resolution in the game's original graphics dialog. The old resolution configuration scripts are obsolete.

To uninstall, remove the three added files and restore any previous loader. Disc-free startup remains unfinished.

Source/build.cmd builds the plugin and runs synthetic tests using Visual Studio C++ x86 tools and the Windows SDK. The included x86 Ultimate ASI Loader is by ThirteenAG and contributors. See its separate license.

## Tested environment

- Windows 11 x64, build 26300.10075.
- CPU: Intel(R) Core(TM) i9-14900KF.
- World Snooker Championship 2005 retail PC v1.0, 32-bit executable, native Direct3D 8.
- Tested wsc2005.exe SHA-256: 3bbf46343dba9dbe7244c9e602600710c6c5dcca4076f40f74afd024d4459257.
- The test used [SafeDiscShim 0.9.0](https://github.com/RibShark/SafeDiscShim/releases/tag/v0.9.0) and the original disc. The supplied WSC2005-SafeDiscShim.cmd sets the RedirectDrvMgt compatibility layer for the launch. SafeDiscShim is a separate prerequisite.
- The game lists display modes reported by the driver. Aiming and mouse alignment passed user testing across the modes tried.

## Gameplay screenshot

![Widescreen gameplay](assets/gameplay.png)
