# Rail Bot Electronic Components
The Rail Bot uses different components composed of a Microcontroller Unit, a DC Motor, a Battery Cell, as well as Breakout boards and Modules for the Buck-Boost Converters, Sensors, and Motor Driver. This README details how to setup the electronic components to build the Rail Bot.

## Parts List (Design BOM)
Refer to the references below to determine components to be connected in the schematics below. For more information about the components, see [rail-bot-electronic-components.md](../../../docs/electronics-docs/rail-bot-electronic-components.md) in [docs/electronics-docs/rail-bot-electronic-components.md](../../../docs/electronics-docs/rail-bot-electronic-components.md).

<div align=center>

| Component							| Reference | Description											|
| :-------------------------------: | :-------: | :---------------------------------------------------: |
| Battery Cell						| `BT`		| 18650 3.7V 9900mAh Li-ion Battery						|
| Manual Power Switch				| `SW`		| Panel-Mount SPST KCD-008 6A 250V-AC Rocker Switch		|
| Buck-Boost Converter (Logic Side)	| `BBC1`	| B6284 Adjustable Output Buck-Boost Converter Module	|
| Buck-Boost Converter (Motor Side)	| `BBC2`	| XL63020 Buck-Boost Converter Module					|
| Microcontroller Unit				| `MCU`		| ESP32-C3 Super Mini									|
| Time-of-Flight Sensor 1			| `ToF1`	| VL53L0X ToF Laser-Range Sensor Breakout Module		|
| Time-of-Flight Sensor 2			| `ToF2`	| VL53L0X ToF Laser-Range Sensor Breakout Module		|
| Motor Driver						| `MD`		| DRV8833 Motor Driver Breakout Board					|
| DC Motor							| `DCM`		| GA12-N20 3V 1:100 RR 150 RPM DC Motor					|
| Status LED						| `STATLED`	| 5mm Standard Through-Hole Red LED						|
| Resistor							| `R`		| 250mW 220Ω Fixed Axial-Leaded Metal Film Resistor		|
| <i><sub>N/A</sub></i>				| `GND`		| Ground												|

</div>
<br/>

## Rail Bot Component Connections Overview Schematic
the image below shows how all components connect to each other. See full image in [docs/assets/electronics-assets/rail-bot-schematics-assets/rail-bot-overview-schematic.png](../../../docs/assets/electronics-assets/rail-bot-schematics-assets/rail-bot-overview-schematic.png).

<div align=center>
<img src="../../../docs/assets/electronics-assets/rail-bot-schematics-assets/rail-bot-overview-schematic.png" alt="Rail Bot Component Connections Overview Schematic Image">
</div>
<br/><br/>

## Rail Bot Power Components Connections Schematic
the image below shows how all power components connect to each other. See full image in [docs/assets/electronics-assets/rail-bot-schematics-assets/power-architecture-schematic.png](../../../docs/assets/electronics-assets/rail-bot-schematics-assets/power-architecture-schematic.png).

<div align=center>
<img src="../../../docs/assets/electronics-assets/rail-bot-schematics-assets/power-architecture-schematic.png" alt="Rail Bot Power Components Connections Schematic Image">
</div>
<br/><br/>

## Rail Bot Microcontroller Unit Connections Schematic
the image below shows how all power components connect to each other. See full image in [docs/assets/electronics-assets/rail-bot-schematics-assets/mcu-pin-connections-schematic.png](../../../docs/assets/electronics-assets/rail-bot-schematics-assets/mcu-pin-connections-schematic.png).

<div align=center>
<img src="../../../docs/assets/electronics-assets/rail-bot-schematics-assets/mcu-pin-connections-schematic.png" alt="Rail Bot Microcontroller Unit Connections Schematic Image">
</div>
<br/><br/>

## Rail Bot Time-of-Flight Sensors Connections Schematic
the image below shows how all power components connect to each other. See full image in [docs/assets/electronics-assets/rail-bot-schematics-assets/vl53l0x-sensor-breakouts-connections-schematic.png](../../../docs/assets/electronics-assets/rail-bot-schematics-assets/vl53l0x-sensor-breakouts-connections-schematic.png).

<div align=center>
<img src="../../../docs/assets/electronics-assets/rail-bot-schematics-assets/vl53l0x-sensor-breakouts-connections-schematic.png" alt="Rail Bot Time-of-Flight Sensors Connections Schematic Image">
</div>
<br/><br/>

## Rail Bot Motor Components Connections Schematic
the image below shows how all power components connect to each other. See full image in [docs/assets/electronics-assets/rail-bot-schematics-assets/drv8833-motor-driver-breakout-connections-schematic.png](../../../docs/assets/electronics-assets/rail-bot-schematics-assets/drv8833-motor-driver-breakout-connections-schematic.png).

<div align=center>
<img src="../../../docs/assets/electronics-assets/rail-bot-schematics-assets/drv8833-motor-driver-breakout-connections-schematic.png" alt="Rail Bot Motor Components Connections Schematic Image">
</div>
<br/><br/>

<br/>
<br/>

---

## END OF DOCUMENT
