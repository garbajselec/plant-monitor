# Plant Monitor

A 4-layer Bluetooth Low Energy plant monitor board, designed in KiCad.

![Render of the Plant Monitor board](board.jpg)

*Render. The light sensor is shown as the planned top-view part.*

> **Known issue: the light sensor looks sideways.**
> U6 uses the side-view VEML7700 (VEML7700-TR, JLC C504893) on a side-view footprint.
> It should be the top-view version (VEML7700-TT, JLC C1850416), which also needs a new footprint.
> Do not order this board expecting the sensor to look up.

## What's on it

| Part | Job |
|---|---|
| STM32L071KBT6 | Microcontroller |
| DA14535MOD | Bluetooth LE module |
| VEML7700 | Ambient light |
| SHTC3 | Temperature and humidity |
| BMP388 | Air pressure |
| CAT24C256 | EEPROM |

## Status

Firmware bring-up.

## Note on 3D models

Some models in `3dmodels/` are simplified stand-ins built from package sizes. The U6 model shows the top-view sensor (the planned fix), not the part the current footprint and order use.
