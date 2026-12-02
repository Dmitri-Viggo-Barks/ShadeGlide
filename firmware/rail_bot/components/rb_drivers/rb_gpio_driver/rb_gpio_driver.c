#include "rb_esp32c3_gpio_regs.h"
#include "rb_gpio_driver.h"

#include <stdint.h>
#include <stdbool.h>



#define TOTAL_GPIO_PIN_COUNT				22U

#define IO_MUX_GPIO_MCU_SEL_GPIO_FUNC		1U

#define GPIO_MATRIX_SIMPLE_GPIO_OUT_PERI	128U
#define GPIO_ENABLE_W1TS_REG_VAL    		1U

#define GPIO_ENABLE_W1TC_REG_VAL			1U

#define GPIO_OUT_W1TS_VAL					1U
#define GPIO_OUT_W1TC_VAL					1U



static inline bool is_valid_gpio_pin(uint8_t gpio_num){
	return (gpio_num >= 0U && gpio_num < TOTAL_GPIO_PIN_COUNT);
}

static inline bool is_valid_gpio_direction(rb_gpio_direction_t direction){
	switch(direction){
		case RB_GPIO_INPUT:
		case RB_GPIO_OUTPUT:
			return true;
		default:
			return false;
	}
}

static inline bool is_valid_gpio_level(rb_gpio_level_t level){
	switch (level){
		case RB_GPIO_HIGH:
		case RB_GPIO_LOW:
			return true;
		default:
			return false;
	}
}

static inline bool is_valid_gpio_pull(rb_gpio_pull_t pull){
	switch (pull){
		case RB_GPIO_PULLUP:
		case RB_GPIO_PULLDOWN:
		case RB_GPIO_PULLNONE:
			return true;
		default:
			return false;
	}
}

static inline bool is_valid_gpio_drive(rb_gpio_drive_t drive){
	switch(drive){
		case RB_GPIO_DRIVE5MA:
		case RB_GPIO_DRIVE10MA:
		case RB_GPIO_DRIVE20MA:
		case RB_GPIO_DRIVE40MA:
			return true;
		default:
			return false;
	}
}



static void gpio_select_gpio_func(uint8_t gpio_num){
	uint32_t reg = IO_MUX_GPIOn_REG(gpio_num);

	reg &= ~IO_MUX_GPIO_MCU_SEL_MASK;
	reg |= (IO_MUX_GPIO_MCU_SEL_GPIO_FUNC << IO_MUX_GPIO_MCU_SEL_FIELDPOS);

	IO_MUX_GPIOn_REG(gpio_num) = reg;
}

static void gpio_set_pull(uint8_t gpio_num, rb_gpio_pull_t pull){
	uint32_t reg = IO_MUX_GPIOn_REG(gpio_num);

	reg &= ~(IO_MUX_GPIO_FUN_WPU_MASK | IO_MUX_GPIO_FUN_WPD_MASK);

	switch(pull){
		case RB_GPIO_PULLUP:
			reg |= IO_MUX_GPIO_FUN_WPU_MASK;
			break;
		case RB_GPIO_PULLDOWN:
			reg |= IO_MUX_GPIO_FUN_WPD_MASK;
			break;
		case RB_GPIO_PULLNONE:
			break;
	}

	IO_MUX_GPIOn_REG(gpio_num) = reg;
}

static void gpio_set_drive(uint8_t gpio_num, rb_gpio_drive_t drive){
	uint32_t reg = IO_MUX_GPIOn_REG(gpio_num);

	reg &= ~IO_MUX_GPIO_FUN_DRV_MASK;
	reg |= ((uint32_t)drive << IO_MUX_GPIO_FUN_DRV_FIELDPOS);

	IO_MUX_GPIOn_REG(gpio_num) = reg;
}



rb_gpio_err_t rb_gpio_set_direction(uint8_t gpio_num, rb_gpio_direction_t direction, rb_gpio_pull_t pull, rb_gpio_drive_t drive) {
	if (!is_valid_gpio_pin(gpio_num)){
		return RB_GPIO_INVALID_PIN_NUMBER;
	}
	else if (!is_valid_gpio_direction(direction)){
		return RB_GPIO_INVALID_DIRECTION;
	}
	else if (!is_valid_gpio_pull(pull)){
		return RB_GPIO_INVALID_PULL;
	}
	else if ((!is_valid_gpio_drive(drive))){
		return RB_GPIO_INVALID_DRIVE;
	}

	gpio_select_gpio_func(gpio_num);
	gpio_set_pull(gpio_num, pull);

	if (direction == RB_GPIO_OUTPUT){
		GPIO_FUNCn_OUT_SEL_CFG_REG(gpio_num) = GPIO_MATRIX_SIMPLE_GPIO_OUT_PERI | GPIO_FUNC_OEN_SEL_MASK;

		gpio_set_drive(gpio_num, drive);

		GPIO_ENABLE_W1TS_REG = (GPIO_ENABLE_W1TS_REG_VAL << gpio_num);
	}
	else if (direction == RB_GPIO_INPUT){
		GPIO_ENABLE_W1TC_REG = (GPIO_ENABLE_W1TC_REG_VAL << gpio_num);
		GPIO_FUNCn_OUT_SEL_CFG_REG(gpio_num) &= ~GPIO_FUNC_OUT_SEL_MASK;
	}

	IO_MUX_GPIOn_REG(gpio_num) |= IO_MUX_GPIO_FUN_IE_MASK;

	return RB_GPIO_NO_ERR;
}

rb_gpio_err_t rb_gpio_set_level(uint8_t gpio_num, rb_gpio_level_t level){
	if (!is_valid_gpio_pin(gpio_num)){
		return RB_GPIO_INVALID_PIN_NUMBER;
	}
	else if (!is_valid_gpio_level(level)){
		return RB_GPIO_INVALID_LEVEL;
	}

	if (level == RB_GPIO_HIGH){
		GPIO_OUT_W1TS_REG = (GPIO_OUT_W1TS_VAL << gpio_num);
	}
	else if (level == RB_GPIO_LOW){
		GPIO_OUT_W1TC_REG = (GPIO_OUT_W1TC_VAL << gpio_num);
	}

	return RB_GPIO_NO_ERR;
}

/* 
rb_gpio_get_level checks the actual physical voltage level, 
not the commanded output voltage level. Maybe, if commanded
output voltage output reading is needed, have 
`rb_gpio_get_level_physical` and `rb_gpio_get_level_commanded`?
*/

rb_gpio_level_t rb_gpio_get_level(uint8_t gpio_num){
	if (!is_valid_gpio_pin(gpio_num)){
		return RB_GPIO_LEVEL_ERR;
	}

	if ((GPIO_IN_REG >> gpio_num) & 1U){
		return RB_GPIO_HIGH;
	}

	return RB_GPIO_LOW;
}