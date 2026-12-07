#include "rb_esp32c3_i2c_regs.h"
#include "rb_i2c_driver.h"

#include <stdint.h>
#include <assert.h>


#define I2C_CMD_WRITE_OP_CODE						1U
#define I2C_CMD_STOP_OP_CODE						2U
#define I2C_CMD_READ_OP_CODE						3U
#define I2C_CMD_END_OP_CODE							4U
#define I2C_CMD_RSTART_OP_CODE						6U


// organize syntax for readability whenn done
// static void i2c_configure_gpio(void);

// static void i2c_configure_clock(void);

// static void i2c_configure_mode(void);

// static void i2c_configure_timing(void);

// static void i2c_configure_filter(void);

// static void i2c_reset_fifo(void);


static void i2c_write_command(
	uint8_t command_index,
	uint8_t byte_num,
	uint8_t ack_check_en,
	uint8_t ack_exp,
	uint8_t ack_value,
	uint8_t op_code
){
	uint32_t command = 0U;

	assert(command_index <= 7U);
	assert(ack_check_en <= 1U && ack_exp <= 1U && ack_value <= 1U);
	assert(op_code <= 6U && op_code != 5U);

	command |= (((uint32_t)byte_num << RB_I2C_COMD_BYTE_NUM_FIELDPOS)
			 | ((uint32_t)ack_check_en << RB_I2C_COMD_ACK_CHECK_EN_FIELDPOS)
			 | ((uint32_t)ack_exp << RB_I2C_COMD_ACK_EXP_FIELDPOS)
			 | ((uint32_t)ack_value << RB_I2C_COMD_ACK_VALUE_FIELDPOS)
			 | ((uint32_t)op_code << RB_I2C_COMD_OP_CODE_FIELDPOS));

	switch (command_index) {
		case 0U:
			RB_I2C_COMD0_REG = command;
			break;
		case 1U:
			RB_I2C_COMD1_REG = command;
			break;
		case 2U:
			RB_I2C_COMD2_REG = command;
			break;
		case 3U:
			RB_I2C_COMD3_REG = command;
			break;
		case 4U:
			RB_I2C_COMD4_REG = command;
			break;
		case 5U:
			RB_I2C_COMD5_REG = command;
			break;
		case 6U:
			RB_I2C_COMD6_REG = command;
			break;
		case 7U:
			RB_I2C_COMD7_REG = command;
			break;
		default:
			break;
	}
}

// static rb_i2c_err_t i2c_execute_transaction(void);

// static void i2c_write_fifo(const uint8_t *data, uint16_t length);

// static void i2c_read_fifo(uint8_t *data, uint16_t length);

// static void i2c_clear_interrupts(void);






rb_i2c_err_t rb_i2c_init(void){
	// i2c_configure_gpio();
	// i2c_configure_clock();
	// i2c_configure_mode();
	// i2c_configure_timing();
	// i2c_configure_filter();
	// i2c_reset_fifo();

	return RB_I2C_NO_ERR;
}

rb_i2c_err_t rb_i2c_write(uint8_t device_addr, const uint8_t *data, uint16_t length){
	
	return RB_I2C_NO_ERR;
}

rb_i2c_err_t rb_i2c_read(uint8_t device_addr, const uint8_t *data, uint16_t length){
	
	return RB_I2C_NO_ERR;
}

rb_i2c_err_t rb_i2c_write_read(uint8_t device_addr, const uint8_t *write_data, uint16_t write_len, uint8_t *read_data, uint16_t read_len){
	
	return RB_I2C_NO_ERR;
}