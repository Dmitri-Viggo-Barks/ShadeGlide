#ifndef RB_I2C_DRIVER_H
#define RB_I2C_DRIVER_H

#include <stdint.h>



#define RB_I2C_SCL_SIGNAL							53U
#define RB_I2C_SDA_SIGNAL							54U


#define RB_I2C_SCLK_DIV_NUM_CONFIGVAL				7U
#define RB_I2C_SCLK_DIV_A_CONFIGVAL					0U
#define RB_I2C_SCLK_DIV_B_CONFIGVAL					1U
#define RB_I2C_SCLK_SEL_CONFIGVAL_XTAL				0U


#define RB_I2C_CMD_WRITE_OP_CODE					1U
#define RB_I2C_CMD_STOP_OP_CODE						2U
#define RB_I2C_CMD_READ_OP_CODE						3U
#define RB_I2C_CMD_END_OP_CODE						4U
#define RB_I2C_CMD_RSTART_OP_CODE					6U



typedef enum {
	RB_I2C_SCL_FREQ_100KHZ = 100000U,
	RB_I2C_SCL_FREQ_400KHZ = 400000U
} rb_i2c_scl_freq_t;

typedef enum {
	RB_I2C_NO_ERR,
	RB_I2C_INVALID_GPIO_NUM,
	RB_I2C_INVALID_ARG,
	RB_I2C_INVALID_ADDR,
	RB_I2C_INVALID_TIMEOUT,
	RB_I2C_INVALID_NACK,
	RB_I2C_INVALID_BUS_ERR,
	RB_I2C_INVALID_FIFO_ERR
} rb_i2c_err_t;



rb_i2c_err_t rb_i2c_init		(uint8_t scl_gpio_num,
								uint8_t sda_gpio_num);

rb_i2c_err_t rb_i2c_write		(uint8_t device_addr,
								const uint8_t *data,
								uint16_t length);

rb_i2c_err_t rb_i2c_read		(uint8_t device_addr,
								uint8_t *data,
								uint16_t length);

rb_i2c_err_t rb_i2c_write_read	(uint8_t device_addr,
								const uint8_t *write_data,
								uint16_t write_len,
								uint8_t *read_data,
								uint16_t read_len);



#endif