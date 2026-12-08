#ifndef RB_GPIO_DRIVER_H
#define RB_GPIO_DRIVER_H

// not finished, subject to change as firmware develops
#include <stdint.h>



#define RB_TOTAL_GPIO_PIN_COUNT						22U

#define RB_IO_MUX_GPIO_MCU_SEL_GPIO_FUNC			1U

#define RB_GPIO_MATRIX_SIMPLE_GPIO_OUT_PERI			128U
#define RB_GPIO_ENABLE_W1TS_REG_VAL    				1U

#define RB_GPIO_ENABLE_W1TC_REG_VAL					1U

#define RB_GPIO_OUT_W1TS_VAL						1U
#define RB_GPIO_OUT_W1TC_VAL						1U



typedef enum {
	RB_GPIO_INPUT,
	RB_GPIO_OUTPUT
} rb_gpio_direction_t;

typedef enum {
	RB_GPIO_HIGH,
	RB_GPIO_LOW,
	RB_GPIO_LEVEL_ERR
} rb_gpio_level_t;

typedef enum {
	RB_GPIO_PULLUP,
	RB_GPIO_PULLDOWN,
	RB_GPIO_PULLNONE
} rb_gpio_pull_t;

typedef enum {
	RB_GPIO_DRIVE5MA = 0,
	RB_GPIO_DRIVE10MA = 2,
	RB_GPIO_DRIVE20MA = 1,
	RB_GPIO_DRIVE40MA = 3
} rb_gpio_drive_t;

typedef enum {
	RB_GPIO_NO_ERR,
	RB_GPIO_INVALID_PIN_NUMBER,
	RB_GPIO_INVALID_DIRECTION,
	RB_GPIO_INVALID_LEVEL,
	RB_GPIO_INVALID_PULL,
	RB_GPIO_INVALID_DRIVE
} rb_gpio_err_t;



rb_gpio_err_t 	rb_gpio_set_direction	(uint8_t gpio_num,
										rb_gpio_direction_t direction,
										rb_gpio_pull_t pull,
										rb_gpio_drive_t drive);

rb_gpio_err_t 	rb_gpio_set_level		(uint8_t gpio_num,
										rb_gpio_level_t level);

rb_gpio_level_t rb_gpio_get_level		(uint8_t gpio_num);

/* 
rb_gpio_get_level checks the actual physical voltage level, 
not the commanded output voltage level. 
*/


#endif