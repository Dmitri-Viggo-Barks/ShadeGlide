/*
Sections: add "TODO" if not configured, add "COMMENT" if comments are in it
1. Hardware Config
2. I2C Config   ----    ----    ----    COMMENT
3. ToF Sensor Config
4. Motor Driver Config
5. Status LED Config
6. BLE Config   ----    ----    ----    TODO
7. Application Config   ----    ----    TODO
*/

#ifndef RB_CONFIG_H
#define RB_CONFIG_H

// Hardware Config for GPIO pins
#define RB_I2C_SDA_GPIO						4U
#define RB_I2C_SCL_GPIO 					3U

#define RB_TOF1_XSHUT_GPIO 					1U
#define RB_TOF2_XSHUT_GPIO 					0U

#define RB_MD_IN1_GPIO 						20U
#define RB_MD_IN2_GPIO 						21U
#define RB_MD_SLEEP_GPIO 					5U

#define RB_STATLED_GPIO 					10U

// I2C Config
#define RB_I2C_FREQUENCY_VAL_HZ 			100000U
// COMMENT: Test if 400kHz could be used, since there are 2 VL53L0X sensors...

#define RB_TOF_DEF_ADDR 					0x29U

// ToF Sensor Config
#define RB_TOF_XSHUT_EN 					1U
#define RB_TOF_XSHUT_DIS 					0U

// Motor Driver Config
#define RB_MD_EN 							1U
#define RB_MD_SLEEP 						0U

// Status LED Config
#define RB_STATLED_ON 						1U
#define RB_STATLED_OFF 						0U

// BLE Config

/*
    Configure when making the BLE communication,
    still learning how to configure at the moment

    TODO: Learn BLE
*/

// Application Config

/*
    Configure in the future

    TODO: Determine obstruction detection range thresholds
    TODO: Implement movement testing observation things
    TODO: BLE use after BLE Config and BLE Communication
    TODO: Determine sensor polling rate

*/

#endif