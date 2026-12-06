#ifndef RB_I2C_DRIVER_H
#define RB_I2C_DRIVER_H

#include <stdint.h>



typedef enum {
	RB_I2C_NO_ERR,
	RB_I2C_INVALID_ARG,
	RB_I2C_INVALID_ADDR,
	RB_I2C_INVALID_TIMEOUT,
	RB_I2C_INVALID_NACK,
	RB_I2C_INVALID_BUS_ERR,
	RB_I2C_INVALID_FIFO_ERR
} rb_i2c_err_t;



rb_i2c_err_t rb_i2c_init		(void);

rb_i2c_err_t rb_i2c_write		(uint8_t device_addr,
								const uint8_t *data,
								uint16_t length);

rb_i2c_err_t rb_i2c_read		(uint8_t device_addr,
								const uint8_t *data,
								uint16_t length);

rb_i2c_err_t rb_i2c_write_read	(uint8_t device_addr,
								const uint8_t *write_data,
								uint16_t write_len,
								uint8_t *read_data,
								uint16_t read_len);



#endif