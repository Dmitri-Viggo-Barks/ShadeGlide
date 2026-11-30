# Rail Bot Electronic Components
## General Procedures
Each requirement for the Rail Bot was assessed so that minimal financial strain imposes to the main financier of the project ([@Dmitri-Viggo-Barks](github.com/Dmitri-Viggo-Barks/)). Though this approach came at a cost of time, as the determining of what would work and checking if they could be acquired took weeks. Testing also took a while as not all components came together. Integration testing was done far later. Fortunately it was semestral break.

The next sections details the electronic components for the Rail Bot.

## Components
<div align=center>

| Component Type					| Determined Component													|
| :-------------------------------: | :-------------------------------------------------------------------: |
| Battery Cell						| 18650 3.7V 9900mAh Protected Lithium-ion Battery Cell					|
| Manual Switch						| KCD-008 250V-AC 6A SPST Rocker Switch									|
| Logic-Side Buck-Boost Converter	| XL63020 3.3Vout 1.3A Buck-Boost Converter Breakout Module				|
| Motor-Side Buck-Boost Converter	| B6284o Adjustable 1V-15.5V 700mA Buck-Boost Converter Breakout Module	|
| Microcontroller Unit				| ESP32-C3 Super Mini													|
| Time-of-Flight Ranging Sensors (2)| GY-VL53L0XV2 Sensor Breakout Modules (2)								|
| DC Motor Driver					| DRV8833 Dual H-Bridge DC Motor Driver									|
| DC Motor							| GA12-N20 3V 1:100RR 1:150RPM DC Motor									|
| Small Status Feedback LED			| 5mm Standard Red Through-Hole LED										|

</div>

full details can be found in [rail-bot-electronic-components.md](/docs/electronics-docs/rail-bot-electronic-components.md) ([/docs/electronics-docs/rail-bot-electronic-components.md](/docs/electronics-docs/rail-bot-electronic-components.md))

## Component Validation Testing
Components were testing by Unit testing and Integration Testing. Documentation on their tests are found in [rail-bot-components-validation-tests.md](/docs/electronics-docs/rail-bot-components-validation-tests.md) ([/docs/electronics-docs/rail-bot-components-validation-tests.md](/docs/electronics-docs/rail-bot-components-validation-tests.md)). The testing documentation can be a reference for testing the components when starting to build the Rail Bot.

## Rail Bot Components Overview
The image below shows how each component connects to one another in a schematic format.

<div align=center>
<img src="../assets/electronics-assets/rail-bot-schematics-assets/rail-bot-overview-schematic-1.png" alt="Rail Bot Components Overview Schematic SVG image">
</div>

See other schematics in [rail-bot-schematics-assets/](/docs/assets/electronics-assets/rail-bot-schematics-assets/) ([/docs/assets/electronics-assets/rail-bot-schematics-assets/](/docs/assets/electronics-assets/rail-bot-schematics-assets/)).

## Implications
It can be seen in the testing documentation that the Battery Cell has not been tested yet. This is because it has not yet been physically acquired. However, after theoretical analysis on the feasibility of the battery, it is concluded that the battery is sufficient for the project. It was only the physical acquiring and testing to determine if the physical component is not defective that is holding the project's progression.

Since it is only one implication with a strong backing of its feasibility, it is decided to move forward on to other milestones and to consider this milestone as officially succeeded. Testing documentation would still be updated to confirm the physical component's safety.


---
Created: 30 November, 2026; Author: [@Dmitri-Viggo-Barks](https://github.com/Dmitri-Viggo-Barks)