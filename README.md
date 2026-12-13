<a id="readme-top"></a>


<div align="center">

[![Contributors][contributors-shield]][contributors-url] &emsp; [![License][license-shield]][license-url]

</div>


<!-- PROJECT LOGO -->
<br/>
<div align="center">
  <a href="https://github.com/Dmitri-Viggo-Barks/ShadeGlide">
    <img src="docs/assets/project-readme-assets/logo.png" alt="Logo" width="200" height="200">
  </a>

  <h3 align="center">ShadeGlide</h3>

  <p align="center">
    <i> App-controlled Curtain Bot </i>
    <br/>
    <br />
    <a href="https://github.com/Dmitri-Viggo-Barks/ShadeGlide"><strong>Explore the repository »</strong></a>
    <br />
    <!-- <a href="https://github.com/Dmitri-Viggo-Barks/ShadeGlide/tree/main/docs/demo.mp4">View Project Demo</a> -->
  </p>
</div>

---

<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li><a href="#about-the-project">About The Project</a></li>
    <li><a href="#how-to-use-the-product">How To Use The Product</a></li>
    <li><a href="#project-milestones">Project Milestones</a></li>
    <li><a href="#getting-started-in-development">Getting Started In Development</a></li>
    <li><a href="#contributing-to-the-project">Contributing To The Project</a></li>
    <li><a href="#projects-license">Project's License</a></li>
    <li><a href="#projects-team-contacts">Project's Team Contacts</a></li>
    <li><a href="#acknowledgments">Acknowledgments</a></li>
  </ol>
</details>

---

## About The Project
<!-- <div align="center">

  <a href="img directory URL goes here">
    <img src="../docs/assets/readme-assets/product-graphic.png" alt="Logo" width="80" height="80">
  </a>

</div> -->

<strong>ShadeGlide</strong> is an open-source personal <strong>embedded systems</strong> project that creates a small, lightweight bot that moves from side to side along a curtain railing to <strong>open or close a curtain</strong>, <strong>wirelessly controlled</strong> by a mobile application.
<br/>
<br/>
The project creates two products, a Rail Bot and a Mobile Application.
<br/>
<br/>
The Rail Bot is controlled by an <strong>ESP32-C3 Super Mini</strong> MCU, with the Smart Switch's MCU commanding the Rail Bot's MCU using <strong>Bluetooth Low Energy</strong>. The Rail Bot moves using a <strong>GA-12 N20 DC Motor</strong> driven by a <strong>DRV8833 Motor Driver Breakout Module</strong>. When the Rail Bot moves, it stops when obstructions are on its way through its <strong>VL53L0X ToF Sensor module</strong>. Both products being powered by a rechargeable Lithium-ion battery.
<br/>
<br/>
<!-- Info about the Mobile Application @jiwooo -->


<div align="center">


<h3 align="center"> <big> Rail Bot </big> <small> built with and in </small> </h3>

![ESP--IDF-VSCode-Extension][ESP--IDF-VSCode-Extension-Badge]![VSCode-Extension][VSCode-Extension-Badge] &ensp;
![KiCad][KiCad-Badge] &ensp;
![CMake][CMake-Badge] &ensp;
![C][C-Badge] &ensp;
![ESP32--C3][ESP32--C3-Badge]

<h3 align="center"> <big> Mobile App </big> <small> built with and in </small> </h3>

<!-- add badges for the frameworks, tools, API, or stack used to make the mobile app @jiwooo -->

</div>


<p align="right">(<a href="#readme-top">back to top</a>)</p>

## How To Use The Product
ShaeGlide has two products to setup. Ensure the curtain rail diameter is at most X mm wide. The mobile application is native to Android. The Rail Bot uses a 18650 3.7V Lithium-Ion Battery, a 9900mAh battery is recommended. 
<br/><br/>

### Installing the Rail Bot:
1. Insert the 18650 3.7V lithium-ion battery in the Rail Bot.
2. Attach the Rail Bot in the curtain rail, clinch both wheels of the Rail Bot on the curtain rail. The curtain rail should be between the Rail Bot's wheels.
3. Turn the Rail Bot on by flipping its power switch ON. The status LED will be lit once the Rail Bot is turned on.

### Installing the Mobile App  <!-- finish ts @jiwooo -->
4. Download the Mobile Application.
5. ...



<div align="center">

  <a href="Instruction GIF directory URL">
    <img src="../docs/assets/readme-assets/intruct-use.gif" alt="Instruction GIF" width="80" height="80">
  </a>

</div>

<p align="right">(<a href="#readme-top">back to top</a>)</p>



## Project Milestones

```mermaid
---
config:
  theme: base
  themeVariables:
    fontSize: '30px'
    cScale0: '#257b5e'
    cScaleLabel0: '#ffffff'
    cScale1: '#2365d0'
    cScaleLabel1: '#ffffff'
    cScale2: '#364253'
    cScaleLabel2: '#f8fafc'
---
timeline
    title Project Timeline Overview
    section FINISHED
        MILESTONE 1 : Determine Rail Bot Electronic Components : Task 3/3
    section CURRENT
        MILESTONE 2 : Develop Rail Bot Firmware : Task 1/4
        MILESTONE 3 : Develop Mobile App Software : Task 0/X
    section UPCOMING
        MILESTONE 4 : Fabricate Rail Bot Body
        MILESTONE 5 : Deployment Environment Testing
```



<details>
<summary><strong><i>(FINISED)</i> MILESTONE 1: Determine Rail Bot Electronic Components</strong></summary>


- [X] Acquire Electronic Components
- [X] Test and Validate Electronic Components
- [X] Prototype Testing

</details>
<details>
<summary><strong><i>(CURRENT)</i> MILESTONE 2: Develop Rail Bot Firmware</strong></summary>


- [ ] Driver development and Testing
- [ ] BLE Communication
- [ ] Application Logic
- [ ] Startup and Initialization

</details>
<details>
<summary><strong><i>(CURRENT)</i> MILESTONE 3: Develop Mobile App Firmware</strong></summary>

<!-- add general objectives or goals for the mobile app @jiwooo , not more than 5 items btw -->

</details>
<details>
<summary><strong>MILESTONE 4: Fabricate Rail Bot Body</strong></summary>
</details>
<details>
<summary><strong>MILESTONE 5: Deployment-Environment Testing</strong></summary>

- [ ] Scenario Testing
- [ ] Troubleshooting

</details>


<p align="right">(<a href="#readme-top">back to top</a>)</p>



## Getting Started In Development

### Clone The Repository
Create a directory for the local copy of the repository on your PC then open a Command Line Interface (Terminal / Powershell / etc.) pointing to that directory. Run the command below to clone the repository:

```bash
  git clone https://github.com/Dmitri-Viggo-Barks/ShadeGlide.git
```
### Development Scope
The project uses frameworks and environments for developing firmware, high-level hardware systems design, and 3D-printing fabrication. Before contributing to the project, read and refer to the project's contributing guidelines in `../.github/`: [`CONTRIBUTING.md`](../.github/CONTRIBUTING.md), it details the specific conventions and practices for developing the project. <br/>
<br/>
Depending on where the contribution scope is, the following are an enumeration of what is recommended to have to begin contributing:

#### Firmware
The project uses an ESP-IDF framework, so either the official Espressif ESP-IDF IDE or the ESP-IDF extension for Visual Studio Code can work.
- Install [ESP-IDF IDE](https://docs.espressif.com/projects/espressif-ide/en/latest/installation.html): https://docs.espressif.com/projects/espressif-ide/en/latest/installation.html
- Install [ESP-IDF Extension for Visual Studio Code](https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/): https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/

#### Electronics
The project uses KiCad version 10 for its high-level electronics system designing, though other programs are viable as long as they follow the project's conventions.
- Install [KiCad](https://www.kicad.org/download/): https://www.kicad.org/download/
- Rail Bot Electronic Components: to be determined
- Smart Switch Electronic Components: to be determined

#### Fabrication
The project's final products have a fabricated 3D-printed body. The programs used for this MILESTONE of the project are yet to be determined.

<p align="right">(<a href="#readme-top">back to top</a>)</p>



## Contributing To The Project
Before contributing to the project, read and refer to the project's contributing guidelines in `../.github/`: [`CONTRIBUTING.md`](../.github/CONTRIBUTING.md). <strong> If the contributor is outside the project's main team, fork the project and begin working there. </strong> Below is a brief process for contributing:

1. <strong>Create and Work on a New Branch</strong> <br/>
```bash
    # 1. Ensure the Feature Branch branches off of the base branch `main`.
    git checkout main                   # or `git switch main`

    # 2. Create and switch to the new branch, replace 'branch-name' with the created branch'es name.
    git checkout -b branch-name         # or `git switch -c branch-name

    # 3. Push the branch to the repository, replace 'branch-name' with the created branch'es name.
    git push -u origin branch-name
```


2. Commit your Changes (follow the project's Commit Conventions in [`CONTRIBUTING.md`](../.github/CONTRIBUTING.md))
4. Push to the Branch
5. Open a Pull Request (follow the project's Pull Request Conventions in [`CONTRIBUTING.md`](../.github/CONTRIBUTING.md))

### Contributors:
<a href="https://github.com/Dmitri-Viggo-Barks/ShadeGlide/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=Dmitri-Viggo-Barks/ShadeGlide" alt="contrib.rocks image" />
</a>

<p align="right">(<a href="#readme-top">back to top</a>)</p>



## Project's Licenses
ShadeGlide is licensed under two licenses. Below shows each license's scope.

<div align=center>

| License            | Scope                                    |
| :----------------: | :--------------------------------------- |
| Apache License 2.0 | Covers all ShadeGlide software, including firmware |
| CERN-OHL-P-2.0     | Covers all ShadeGlide hardware design files |




</div>


<p align="right">(<a href="#readme-top">back to top</a>)</p>


## Project's Team Contacts
[@Dmitri-Viggo-Barks](https://github.com/Dmitri-Viggo-Barks): <br/>
&emsp; Facebook: https://www.facebook.com/dmitriviggobarks <br/>
&emsp; Instagram: https://www.instagram.com/dmitri.brks/ <br/>
&emsp; Gmail: dmitriviggomajorenos.business@gmail.com <br/>

[@jiwooohtmlcool](https://github.com/jiwooohtmlcool): <br/>
<!-- place ur contacts here if u want @jiwooo -->

<p align="right">(<a href="#readme-top">back to top</a>)</p>


<!-- ACKNOWLEDGMENTS -->
## Acknowledgments
The sources below are acknowledged to be useful for the development of the project. Some are references and implemented to the project's development.

* [ESP32-C3 Super Mini KiCad Symbol](https://gitlab.warpzone.ms/infrastruktur/speaker-switcher/-/blob/a1d6ea9e9f12e4f386fc843185724b4619c5ae06/hardware/KiCad_ESP32-C3-SuperMini/ESP32-C3-SuperMini.kicad_sym) from [GitLab repository "Speaker Switcher"](https://gitlab.warpzone.ms/infrastruktur/speaker-switcher)
* [README.md template](https://github.com/othneildrew/Best-README-Template/blob/fc444eb7b04b2e4863f6080b1507a219e95103fa/BLANK_README.md) from [GitHub repository "Best-README-Template"](https://github.com/othneildrew/Best-README-Template)
* [ESP32-C3 Super Mini Technical Reference Manual](https://documentation.espressif.com/esp32-c3_technical_reference_manual_en.pdf) by [Espressif Systems](https://www.espressif.com/)


<p align="right">(<a href="#readme-top">back to top</a>)</p>

<br/>
<br/>

---

#### END OF DOCUMENT



<!-- LINKS & IMAGES -->
[contributors-shield]: https://img.shields.io/github/contributors/Dmitri-Viggo-Barks/ShadeGlide.svg?style=for-the-badge
[contributors-url]: https://github.com/Dmitri-Viggo-Barks/ShadeGlide/graphs/contributors
[license-shield]: https://img.shields.io/github/license/Dmitri-Viggo-Barks/ShadeGlide.svg?style=for-the-badge
[license-url]: https://github.com/Dmitri-Viggo-Barks/ShadeGlide/blob/master/LICENSE.txt


[3d--printing-topic-Badge]: https://img.shields.io/badge/-3d--printing-green?style=flat
[bare--metal-programming-topic-Badge]: https://img.shields.io/badge/-bare%20metal%20programming-green?style=flat
[bluetooth-low-energy-topic-Badge]: https://img.shields.io/badge/-bluetooth%20low%20energy-green?style=flat
[curtain-bot-topic-Badge]: https://img.shields.io/badge/-curtain%20bot-green?style=flat
[electronics-topic-Badge]: https://img.shields.io/badge/-electronics-green?style=flat
[embedded-systems-topic-Badge]: https://img.shields.io/badge/-embedded%20systems-green?style=flat
[esp--idf-framework-topic-Badge]: https://img.shields.io/badge/-esp--idf%20framework-green?style=flat
[esp32--c3-topic-Badge]: https://img.shields.io/badge/-esp32--c3-green?style=flat
[esp32--c3-super-mini-topic-Badge]: https://img.shields.io/badge/-esp32--c3%20super%20mini-green?style=flat
[firmware-development-topic-Badge]: https://img.shields.io/badge/-firmware%20development-green?style=flat
[hardware-topic-Badge]: https://img.shields.io/badge/-hardware-green?style=flat
[microcontroller-programming-topic-Badge]: https://img.shields.io/badge/-microcontroller%20programming-green?style=flat
[wireless-communication-topic-Badge]: https://img.shields.io/badge/-wireless%20communication-green?style=flat


[KiCad-Badge]: https://img.shields.io/badge/kicad-%23314CB0.svg?style=for-the-badge&logo=kicad&logoColor=white
[CMake-Badge]: https://img.shields.io/badge/CMake-%23008FBA.svg?style=for-the-badge&logo=cmake&logoColor=white
[ESP--IDF-VSCode-Extension-Badge]: https://img.shields.io/badge/+-white?style=for-the-badge&logo=Espressif
[VSCode-Extension-Badge]: https://custom-icon-badges.demolab.com/badge/-ESP--IDF%20VSCode%20Extension-0078d7.svg?style=for-the-badge&logo=visualstudiocode&logoColor=white
[C-Badge]: https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white
[ESP32--C3-Badge]: https://img.shields.io/badge/-ESP32--C3-red?style=for-the-badge&logo=espressif&logoColor=white


[Facebook-Profile-Badge]: https://img.shields.io/badge/-Facebook%3A%20%20%20%20%20Dmitri%20Viggo%20Barks-1877F2?style=flat-square&logo=Facebook
[Facebook-Profile-URL]: https://www.facebook.com/dmitriviggobarks
[Instagram-Profile-Badge]: https://img.shields.io/badge/-Instagram%3A%20%20%20%20%20%40dmitri.brks-E1306C?style=flat-square&logo=Instagram
[Instagram-Profile-URL]: https://www.instagram.com/dmitri.brks/