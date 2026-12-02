#include "rb_bsp_init.h"
#include "rb_config.h"
#include "rb_gpio_driver.h"

#include <stdint.h>
#include <stddef.h>



#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof((arr)[0]))


static const uint8_t rb_config_gpio_output_pins[] = {
	BOT_MD_SLEEP_GPIO,
	BOT_MD_IN1_GPIO,
	BOT_MD_IN2_GPIO,
	BOT_TOF_1_XSHUT_GPIO,
	BOT_TOF_2_XSHUT_GPIO,
	BOT_STATLED_GPIO
};

static const uint8_t rb_config_gpio_input_pins[] = {
	BOT_I2C_SCL_GPIO,
	BOT_I2C_SDA_GPIO
};



static rb_gpio_err_t rb_bsp_configure_output(
	uint8_t gpio_num,
	rb_gpio_level_t initial_level,
	rb_gpio_drive_t drive
){
	rb_gpio_err_t err;

	// set output latch before enabling output driver

	err = rb_gpio_set_level(gpio_num, initial_level);

	if (err != RB_GPIO_NO_ERR){
		return err;
	}

	return rb_gpio_set_direction(
		gpio_num, 
		RB_GPIO_OUTPUT,
		RB_GPIO_PULLNONE,
		drive
	);
}


rb_gpio_err_t rb_bsp_init(void){
	rb_gpio_err_t err;

	/*
	Initialize the motor driver control pins, keep the motor driver asleep
	and motor control pins LOW before configuring them to be used
	*/

	for (
		size_t rb_config_gpio_output_pin = 0;
		rb_config_gpio_output_pin < ARRAY_SIZE(rb_config_gpio_output_pins);
		rb_config_gpio_output_pin++
	)
	{
		err = rb_bsp_configure_output(
			rb_config_gpio_output_pins[rb_config_gpio_output_pin],
			RB_GPIO_LOW,
			RB_GPIO_DRIVE5MA
		);

		if (err != RB_GPIO_NO_ERR){
			return err;
		}
	}

	/*
	I2C driver will configure their peripheral connectection and 
	required electrical behavior instead of here
	*/

	for (
		size_t rb_config_gpio_input_pin = 0;
		rb_config_gpio_input_pin < ARRAY_SIZE(rb_config_gpio_input_pins);
		rb_config_gpio_input_pin++
	)
	{
		err = rb_gpio_set_direction(
			rb_config_gpio_input_pins[rb_config_gpio_input_pin],
			RB_GPIO_INPUT,
			RB_GPIO_PULLNONE,
			RB_GPIO_DRIVE5MA
		);

		if (err != RB_GPIO_NO_ERR){
			return err;
		}
	}

	return RB_GPIO_NO_ERR;
}
