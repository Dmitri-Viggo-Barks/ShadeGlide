# Unit Test 1
used last codebase from `commit e684293`

<strong> Last Implementation: GPIO DRIVER </strong>

## Simple single GPIO pin HIGH-LOW loop
A single chosen pin is set HIGH then LOW repeatedly in intervals of 1 second, with no pull resistor and an arbitrary current drive.

### Test Result: `Passed` <br/>

### Observations:
- The pin, when set low, output a voltage of around an average of 0.12V. (human measured times).
- The pin, when set high, output a voltage of around an average of 3.32V. (human measured times).
- The intervals of these HIGHs and LOWs were about consistent to 1 second. <br/>
<br/>
<br/>

- The sorrounding pins were held at a voltage level of around 1.5V-1.69V


### Discussion
The chosen pin's behavior was expected and is considered passed. The rest of the pins posed a risk however. Researching online, this may be due to undefined impedance within the pins since they are unused. Perhaps an implementation of having them configured to not behave like this would be needed as these are likely to cause power issues. This will be added to `TODO.md`.
<br/><br/>
Nov 26, 2026
<br/><br/>


# Unit Test 2
used last codebase from `commit d97e1e506ebbb6ab585599cce9876840a7f8e860`

<strong> Last Implementation: BSP Initialization </strong>

## Simple single GPIO pin HIGH-LOW loop
The status LED pin was chosen to be tested. The same as the last test, the pin was set HIGH then LOW repeatedly at intervals of 1 second. This time, implementing the `bsp_init()` feature instead of manual initialization.

### Test Result: `Passed` <br/>

### Observations:
- The pin, when set low, output a voltage of around an average of 0V. (human measured times).
- The pin, when set high, output a voltage of around an average of 3.34V. (human measured times).
- The intervals of these HIGHs and LOWs were about consistent to 1 second.
- All Rail Bot to-be-used pins are initialized (set to LOW at initialization) except for the configured Status LED pin.
- GPIO3 and GPIO4 show behavior related to high impedance (stray voltage reading from multimeter's current leakage).
- GPIO8 and GPIO9 are expectedly HIGH as strapping pins.
<br/>
<br/>

- GPIO2 and GPIO7 fluctuates between ~1.5V-1.7V.
- GPIO6 has a reading of <strong> ~3.5V </strong>



### Discussion
The `bsp_init()` feature worked as expected. All GPIO pins that are meant to be were able to be initialized successfully and intentionally. The GPIO driver also worked seemlessly with the BSP initialization both during its use by the BSP initialization and after it. Strapping pins stayed HIGH as expected as they are not included in the BSP initializaiton. GPIO3 and GPIO4 behaviors match with expected Input state high-impedance behaviors.

Some GPIO pins are concerning, specifically GPIO2, GPIO7, and especially GPIO6. GPIO2 and GPIO7 seem to likely be floating or weakly biased. Further work on them may be required if they affect power. However, GPIO6 seems abnormal. When measured using 2 different multimeters, on and not on a breadboard, its readings are still 3.5V. Likely a hardware issue, though it needs be addressed as this will likely affect power.
<br/><br/>
Dec 2, 2026
<br/><br/>


# Unit Test 3
used last codebase from `commit 75b7399cb7292a44c6633283cfdee5447436a6d9`

<strong> Last Implementation: I2C Driver, GPIO configuration </strong>

## Multiple Case LED HIGH-LOW Loop
The status LED pin was chosen to be tested. Both the `bsp_init` and `rb_i2c_driver: i2c_init` implementations were tested in a way where each were isolated as two tests in one go. If `bsp_init` fails, the LED lights for 5 seconds then off for half a second, looping; if `i2c_init` fails, the LED lights blinks with each pass being 1/4 of a second, looping; if both do not fail, the LED lights for 2 seconds and off for only 1, looping. Three rounds were done: one right after flashing, one with ESP-IDF provided debugging, and one with an intentional wrong GPIO configuration for both the I2C gpio pin assignments.

### Test Result: `Passed` (3/3) <br/>

### Observations:
- The Status LED behaved according to the "no fail" state and did so for all test cases.
- When intentionally configured with the wrong GPIO pins, the proper error from `i2c_init` was produced as seen during the test with the debugger (`RB_I2C_INVALID_GPIO_NUM`).
<br/>
<br/>



### Discussion
`i2c_init` with its current implementation works as intended, successfully routing the GPIO pins passed unto it to the I2C peripheral Serial Clock and Data configurations. However, it should be noted that `i2c_init` is not in its final form as it could use more parameters concerning the device addresses of both ToF sensors. Though this would be subject to future thought as this could just be handled by `rb_tof_driver`.
<br/><br/>
Dec 9, 2026
<br/><br/>
