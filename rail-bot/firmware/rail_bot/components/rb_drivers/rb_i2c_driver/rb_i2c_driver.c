#include "rb_esp32c3_gpio_regs.h"
#include "rb_esp32c3_i2c_regs.h"
#include "rb_esp32c3_sys_regs.h"
#include "rb_i2c_driver.h"
#include "rb_gpio_driver.h"

#include <stdint.h>
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

// organize syntax for readability whenn done




static inline bool is_valid_gpio_pin(uint8_t gpio_num){
	return (gpio_num < RB_TOTAL_GPIO_PIN_COUNT);
}


static void i2c_clear_interrupts(void){
	RB_I2C_INT_CLR_REG = RB_I2C_TRANS_COMPLETE_INT_CLR_MASK
						| RB_I2C_NACK_INT_CLR_MASK
						| RB_I2C_TIME_OUT_INT_CLR_MASK
						| RB_I2C_ARBITRATION_LOST_INT_CLR_MASK;
}


static void i2c_configure_gpio_mux(uint8_t gpio_num){
	uint32_t reg = RB_IO_MUX_GPIOn_REG(gpio_num);

	reg &= ~(RB_IO_MUX_GPIO_MCU_SEL_MASK
			| RB_IO_MUX_GPIO_FUN_WPU_MASK
			| RB_IO_MUX_GPIO_FUN_WPD_MASK);

	reg |= (1U << RB_IO_MUX_GPIO_MCU_SEL_FIELDPOS
			| RB_IO_MUX_GPIO_FUN_IE_MASK);

	RB_IO_MUX_GPIOn_REG(gpio_num) = reg;
}

static void i2c_configure_gpio_input(uint8_t gpio_num, uint8_t signal_num){
	assert(signal_num == RB_I2C_SCL_SIGNAL
		|| signal_num == RB_I2C_SDA_SIGNAL
	);
	
	uint32_t reg = RB_GPIO_FUNCn_IN_SEL_CFG_REG(signal_num);

	reg &= ~(RB_GPIO_FUNC_IN_SEL_MASK
			| RB_GPIO_SIG_IN_SEL_MASK);
	
	reg |= (((uint32_t)gpio_num << RB_GPIO_FUNC_IN_SEL_FIELDPOS)
			| (1U << RB_GPIO_SIG_IN_SEL_FIELDPOS)); 

	RB_GPIO_FUNCn_IN_SEL_CFG_REG(signal_num) = reg;
}

static void i2c_configure_gpio_output(uint8_t gpio_num, uint8_t signal_num){
	assert(signal_num == RB_I2C_SCL_SIGNAL
		|| signal_num == RB_I2C_SDA_SIGNAL
	);

	uint32_t reg = RB_GPIO_FUNCn_OUT_SEL_CFG_REG(gpio_num);

	reg &= ~(RB_GPIO_FUNC_OUT_SEL_MASK
			| RB_GPIO_FUNC_OEN_SEL_MASK);

	reg |= ((uint32_t)signal_num << RB_GPIO_FUNC_OUT_SEL_FIELDPOS);

	RB_GPIO_FUNCn_OUT_SEL_CFG_REG(gpio_num) = reg;
}


static void i2c_configure_gpio(uint8_t scl_gpio_num, uint8_t sda_gpio_num){
	i2c_configure_gpio_mux(scl_gpio_num);
	i2c_configure_gpio_mux(sda_gpio_num);

	RB_GPIO_PINn_REG(scl_gpio_num) |= RB_GPIO_PIN_PAD_DRIVER_MASK;
	RB_GPIO_PINn_REG(sda_gpio_num) |= RB_GPIO_PIN_PAD_DRIVER_MASK;

	i2c_configure_gpio_input(scl_gpio_num, RB_I2C_SCL_SIGNAL);
	i2c_configure_gpio_input(sda_gpio_num, RB_I2C_SDA_SIGNAL);

	i2c_configure_gpio_output(scl_gpio_num, RB_I2C_SCL_SIGNAL);
	i2c_configure_gpio_output(sda_gpio_num, RB_I2C_SDA_SIGNAL);
}



static void i2c_enable_peripheral(void){
	RB_SYSTEM_PERIP_CLK_EN0_REG |= RB_SYSTEM_EXT0_CLK_EN_MASK;

	RB_SYSTEM_PERIP_RST_EN0_REG |= RB_SYSTEM_EXT0_RST_MASK;
	RB_SYSTEM_PERIP_RST_EN0_REG &= ~RB_SYSTEM_EXT0_RST_MASK;
}


static void i2c_configure_clock(rb_i2c_scl_freq_t scl_freq_hz){
	uint32_t reg = RB_I2C_CLK_CONF_REG, div_num;

	// default to 100kHz
	div_num = RB_I2C_SCLK_DIV_NUM_100KHZCONFIGVAL;

	if (scl_freq_hz == RB_I2C_SCL_FREQ_400KHZ)
		div_num = RB_I2C_SCLK_DIV_NUM_400KHZCONFIGVAL;


	reg &= ~(RB_I2C_SCLK_ACTIVE_MASK
			| RB_I2C_SCLK_SEL_MASK
			| RB_I2C_SCLK_DIV_NUM_MASK
			| RB_I2C_SCLK_DIV_A_MASK
			| RB_I2C_SCLK_DIV_B_MASK);
	
	reg |= ((div_num << RB_I2C_SCLK_DIV_NUM_FIELDPOS)
			| (RB_I2C_SCLK_DIV_A_CONFIGVAL << RB_I2C_SCLK_DIV_A_FIELDPOS)
			| (RB_I2C_SCLK_DIV_B_CONFIGVAL << RB_I2C_SCLK_DIV_B_FIELDPOS)
			| (RB_I2C_SCLK_SEL_XTALCONFIGVAL << RB_I2C_SCLK_SEL_FIELDPOS
			| RB_I2C_SCLK_ACTIVE_MASK));
	
	RB_I2C_CLK_CONF_REG = reg;

	RB_I2C_CTR_REG |= RB_I2C_CLK_EN_MASK;
}


static void i2c_configure_mode(void){
	uint32_t reg = RB_I2C_CTR_REG;

	reg |= RB_I2C_MS_MODE_MASK;

	RB_I2C_CTR_REG = reg;
}


static void i2c_configure_timing(rb_i2c_scl_freq_t scl_freq_hz){
	uint32_t reg;
	uint8_t scl_low_period_configval, scl_high_period_configval, 
			scl_wait_high_period_configval, sda_sample_time_configval,
			scl_start_hold_time_configval, scl_rstart_setup_time_configval,
			scl_stop_hold_time_configval, scl_stop_setup_time_configval;
	
	// 100khz would be the default
	scl_low_period_configval = RB_I2C_SCL_LOW_PERIOD_100KHZCONFIGVAL;
	scl_high_period_configval = RB_I2C_SCL_HIGH_PERIOD_100KHZCONFIGVAL;
	scl_wait_high_period_configval = RB_I2C_SCL_WAIT_HIGH_PERIOD_100KHZCONFIGVAL;
	sda_sample_time_configval = RB_I2C_SDA_SAMPLE_TIME_100KHZCONFIGVAL;
	scl_start_hold_time_configval = RB_I2C_SCL_START_HOLD_TIME_100KHZCONFIGVAL;
	scl_rstart_setup_time_configval = RB_I2C_SCL_RSTART_SETUP_TIME_100KHZCONFIGVAL;
	scl_stop_hold_time_configval = RB_I2C_SCL_STOP_HOLD_TIME_100KHZCONFIGVAL;
	scl_stop_setup_time_configval = RB_I2C_SCL_STOP_SETUP_TIME_100KHZCONFIGVAL;

	if (scl_freq_hz == RB_I2C_SCL_FREQ_400KHZ){
		scl_low_period_configval = RB_I2C_SCL_LOW_PERIOD_400KHZCONFIGVAL;
		scl_high_period_configval = RB_I2C_SCL_HIGH_PERIOD_400KHZCONFIGVAL;
		scl_wait_high_period_configval = RB_I2C_SCL_WAIT_HIGH_PERIOD_400KHZCONFIGVAL;
		sda_sample_time_configval = RB_I2C_SDA_SAMPLE_TIME_400KHZCONFIGVAL;
		scl_start_hold_time_configval = RB_I2C_SCL_START_HOLD_TIME_400KHZCONFIGVAL;
		scl_rstart_setup_time_configval = RB_I2C_SCL_RSTART_SETUP_TIME_400KHZCONFIGVAL;
		scl_stop_hold_time_configval = RB_I2C_SCL_STOP_HOLD_TIME_400KHZCONFIGVAL;
		scl_stop_setup_time_configval = RB_I2C_SCL_STOP_SETUP_TIME_400KHZCONFIGVAL;
	}
	
	reg = RB_I2C_SCL_LOW_PERIOD_REG;
	reg &= ~RB_I2C_SCL_LOW_PERIOD_MASK;
	reg |= (scl_low_period_configval << RB_I2C_SCL_LOW_PERIOD_FIELDPOS);
	RB_I2C_SCL_LOW_PERIOD_REG = reg;

	reg = RB_I2C_SCL_HIGH_PERIOD_REG;
	reg &= ~(RB_I2C_SCL_HIGH_PERIOD_MASK
			| RB_I2C_SCL_WAIT_HIGH_PERIOD_MASK);
	reg |= ((scl_high_period_configval << RB_I2C_SCL_HIGH_PERIOD_FIELDPOS)
			| (scl_wait_high_period_configval << RB_I2C_SCL_WAIT_HIGH_PERIOD_FIELDPOS));
	RB_I2C_SCL_HIGH_PERIOD_REG = reg;

	reg = RB_I2C_SDA_HOLD_REG;
	reg &= ~RB_I2C_SDA_HOLD_TIME_MASK;
	reg |= (RB_I2C_SDA_HOLD_TIME_CONFIGVAL << RB_I2C_SDA_HOLD_TIME_FIELDPOS);
	RB_I2C_SDA_HOLD_REG = reg;

	reg = RB_I2C_SDA_SAMPLE_REG;
	reg &= ~RB_I2C_SDA_SAMPLE_TIME_MASK;
	reg |= (sda_sample_time_configval << RB_I2C_SDA_SAMPLE_TIME_FIELDPOS);
	RB_I2C_SDA_SAMPLE_REG = reg;

	reg = RB_I2C_SCL_START_HOLD_REG;
	reg &= ~RB_I2C_SCL_START_HOLD_TIME_MASK;
	reg |= (scl_start_hold_time_configval << RB_I2C_SCL_START_HOLD_TIME_FIELDPOS);
	RB_I2C_SCL_START_HOLD_REG = reg;

	reg = RB_I2C_SCL_RSTART_SETUP_REG;
	reg &= ~RB_I2C_SCL_RSTART_SETUP_TIME_MASK;
	reg |= (scl_rstart_setup_time_configval << RB_I2C_SCL_RSTART_SETUP_TIME_FIELDPOS);
	RB_I2C_SCL_RSTART_SETUP_REG = reg;

	reg = RB_I2C_SCL_STOP_HOLD_REG;
	reg &= ~RB_I2C_SCL_STOP_HOLD_TIME_MASK;
	reg |= (scl_stop_hold_time_configval << RB_I2C_SCL_STOP_HOLD_TIME_FIELDPOS);
	RB_I2C_SCL_STOP_HOLD_REG = reg;

	reg = RB_I2C_SCL_STOP_SETUP_REG;
	reg &= ~RB_I2C_SCL_STOP_SETUP_TIME_MASK;
	reg |= (scl_stop_setup_time_configval << RB_I2C_SCL_STOP_SETUP_TIME_FIELDPOS);
	RB_I2C_SCL_STOP_SETUP_REG = reg;
}


static uint8_t i2c_get_tx_fifo_count(void){
	return (uint8_t)((RB_I2C_SR_REG & RB_I2C_TXFIFO_CNT_MASK)
					>> RB_I2C_TXFIFO_CNT_FIELDPOS);
}

static uint8_t i2c_get_rx_fifo_count(void){
	return (uint8_t)((RB_I2C_SR_REG & RB_I2C_RXFIFO_CNT_MASK)
					>> RB_I2C_RXFIFO_CNT_FIELDPOS);
}

static void i2c_reset_fifo(void){
	uint32_t reg = RB_I2C_FIFO_CONF_REG;

	reg |= (RB_I2C_TX_FIFO_RST_MASK
			| RB_I2C_RX_FIFO_RST_MASK);
	
	RB_I2C_FIFO_CONF_REG = reg;

	reg &= ~(RB_I2C_TX_FIFO_RST_MASK
			| RB_I2C_RX_FIFO_RST_MASK);

	RB_I2C_FIFO_CONF_REG = reg;
}

static void i2c_configure_fifo(void){
	uint32_t reg = RB_I2C_FIFO_CONF_REG;

	reg &= ~(RB_I2C_NONFIFO_EN_MASK
			| RB_I2C_FIFO_PRT_EN_MASK);
	
	RB_I2C_FIFO_CONF_REG = reg;

	i2c_reset_fifo();
}


// static void i2c_configure_filter(void);


static rb_i2c_err_t i2c_write_fifo(const uint8_t *data, uint16_t length){
	if (data == NULL || length == 0U || length > RB_I2C_FIFO_CAPACITY)
		return RB_I2C_INVALID_FIFO;

	uint8_t tx_count = i2c_get_tx_fifo_count();

	if ((tx_count + length) > RB_I2C_FIFO_CAPACITY)
		return RB_I2C_INVALID_FIFO;

	for (uint16_t i = 0U; i < length; i++)
		RB_I2C_DATA_REG = data[i];

	return RB_I2C_NO_ERR;
}

static rb_i2c_err_t i2c_read_fifo(uint8_t *data, uint16_t length){
	if (data == NULL || length == 0U || length > RB_I2C_FIFO_CAPACITY)
		return RB_I2C_INVALID_FIFO;

	uint8_t rx_count = i2c_get_rx_fifo_count();

	if (rx_count < length)
		return RB_I2C_INVALID_FIFO;

	for (uint16_t i = 0U; i < length; i++)
		data[i] = (uint8_t)(RB_I2C_DATA_REG & RB_I2C_FIFO_RDATA_MASK);

	return RB_I2C_NO_ERR;
}



static void i2c_write_command(
	uint8_t command_index,
	uint8_t byte_num,
	uint8_t ack_check_en,
	uint8_t ack_exp,
	uint8_t ack_value,
	uint8_t op_code
){
	uint32_t command = 0U;

	assert(
		(command_index <= 7U) &&
		(ack_check_en <= 1U 
		&& ack_exp <= 1U
		&& ack_value <= 1U) &&
		(op_code == RB_I2C_CMD_END_OP_CODE
		|| op_code == RB_I2C_CMD_READ_OP_CODE
		|| op_code == RB_I2C_CMD_RSTART_OP_CODE
		|| op_code == RB_I2C_CMD_STOP_OP_CODE
		|| op_code == RB_I2C_CMD_WRITE_OP_CODE)
	);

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

static void i2c_write_start_command(uint8_t command_index){
	i2c_write_command(
		command_index, 
		0U, 
		0U, 
		0U, 
		0U, 
		RB_I2C_CMD_RSTART_OP_CODE);
}

static void i2c_write_write_command(uint8_t command_index, uint8_t byte_num){
	assert(byte_num > 0U);

	i2c_write_command(
		command_index, 
		byte_num, 
		1U, 
		0U, 
		0U, 
		RB_I2C_CMD_WRITE_OP_CODE);
}

static void i2c_write_read_command(uint8_t command_index, uint8_t byte_num, uint8_t ack_value){
	assert(byte_num > 0U 
		&& ack_value <= 1U);

	i2c_write_command(
		command_index, 
		byte_num,
		0U,
		0U,
		ack_value,
		RB_I2C_CMD_READ_OP_CODE);
}

static void i2c_write_stop_command(uint8_t command_index){
	i2c_write_command(
		command_index,
		0U,
		0U,
		0U,
		0U,
		RB_I2C_CMD_STOP_OP_CODE
	);
}


static rb_i2c_err_t i2c_wait_for_completion(void){
	for (uint32_t i = 0U; i < RB_I2C_TRANS_TIMEOUT_COUNT; i++){
		uint32_t int_raw_reg = RB_I2C_INT_RAW_REG;

		if (int_raw_reg & RB_I2C_NACK_INT_CLR_MASK)
			return RB_I2C_INVALID_NACK;
		
		if (int_raw_reg & RB_I2C_TIME_OUT_INT_CLR_MASK)
			return RB_I2C_INVALID_TIMEOUT;

		if (int_raw_reg & RB_I2C_ARBITRATION_LOST_INT_CLR_MASK)
			return RB_I2C_INVALID_BUS;

		if (int_raw_reg & RB_I2C_TRANS_COMPLETE_INT_CLR_MASK)
			return  RB_I2C_NO_ERR;
	}

	return RB_I2C_INVALID_TIMEOUT;
}
// static rb_i2c_err_t i2c_execute_transaction(void);




rb_i2c_err_t rb_i2c_init(uint8_t scl_gpio_num, uint8_t sda_gpio_num, rb_i2c_scl_freq_t scl_freq_hz){
	if ((!is_valid_gpio_pin(scl_gpio_num) || 
		!is_valid_gpio_pin(sda_gpio_num)) ||
		(scl_gpio_num == sda_gpio_num)) 
		return RB_I2C_INVALID_GPIO_NUM;
	if (scl_gpio_num != 3U || sda_gpio_num != 4U)
		return RB_I2C_INVALID_GPIO_NUM;
	/* About the `if` statement above, its not an actual logic
	check, just used for the bot's GPIO assignment check during
	runtime. maybe I'll implement something better in the future.
	- barks */
	if (scl_freq_hz != RB_I2C_SCL_FREQ_100KHZ &&
		scl_freq_hz != RB_I2C_SCL_FREQ_400KHZ)  // this is only cos the tof sensors support these
		return RB_I2C_INVALID_SCL_FREQ;
	
	assert(
		(scl_gpio_num == 3U && sda_gpio_num == 4U) &&
		(scl_freq_hz == RB_I2C_SCL_FREQ_100KHZ
		|| scl_freq_hz == RB_I2C_SCL_FREQ_400KHZ)
	);

	i2c_enable_peripheral();
	i2c_configure_gpio(scl_gpio_num, sda_gpio_num);
	i2c_configure_clock(scl_freq_hz);
	i2c_configure_mode();
	i2c_configure_timing(scl_freq_hz);
	i2c_configure_fifo();
	// i2c_configure_filter();

	RB_I2C_CTR_REG |= RB_I2C_CONF_UPGATE_MASK;

	return RB_I2C_NO_ERR;
}

rb_i2c_err_t rb_i2c_write(uint8_t device_addr, const uint8_t *data, uint16_t length){
	if (device_addr > 127)
		return RB_I2C_INVALID_ADDR;
	if (data == NULL || 
		length == 0U ||
		length > (RB_I2C_FIFO_CAPACITY - 1U))
		return RB_I2C_INVALID_ARG;

	i2c_reset_fifo();
	i2c_clear_interrupts();

	i2c_write_start_command(0U);
	i2c_write_write_command(1U, (uint8_t)(length + 1U));
	i2c_write_stop_command(2U);

	uint8_t addr_byte = (uint8_t)(device_addr << 1U);

	rb_i2c_err_t err;
	
	err = i2c_write_fifo(&addr_byte, 1U);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	err = i2c_write_fifo(data, length);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	uint32_t reg = RB_I2C_CTR_REG;

	reg |= RB_I2C_CONF_UPGATE_MASK;
	RB_I2C_CTR_REG = reg;

	reg |= RB_I2C_TRANS_START_MASK;
	RB_I2C_CTR_REG = reg;

	err = i2c_wait_for_completion();
	
	goto cleanup;

	cleanup:
		i2c_reset_fifo();
		i2c_clear_interrupts();

		return err;
}

rb_i2c_err_t rb_i2c_read(uint8_t device_addr, uint8_t *data, uint16_t length){
	if (device_addr > 127U)
		return RB_I2C_INVALID_ADDR;

	if (data == NULL ||
		length == 0U ||
		length > RB_I2C_FIFO_CAPACITY)
		return RB_I2C_INVALID_ARG;

	assert(device_addr <= 127U &&
			data != NULL &&
			length != 0U &&
			length <= RB_I2C_FIFO_CAPACITY);

	uint8_t addr_byte = (uint8_t)((device_addr << 1U) | 1U);

	i2c_reset_fifo();
	i2c_clear_interrupts();

	i2c_write_start_command(0U);
	i2c_write_write_command(1U, 1U);

	if (length > 1U){
		i2c_write_read_command(2U, (uint8_t)(length - 1U), 0U);
		i2c_write_read_command(3U, 1U, 1U);
		i2c_write_stop_command(4U);
	}
	else {
		i2c_write_read_command(2U, 1U, 1U);
		i2c_write_stop_command(3U);
	}

	rb_i2c_err_t err;

	err = i2c_write_fifo(&addr_byte, 1U);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	uint32_t reg = RB_I2C_CTR_REG;

	reg |= RB_I2C_CONF_UPGATE_MASK;
	RB_I2C_CTR_REG = reg;

	reg |= RB_I2C_TRANS_START_MASK;
	RB_I2C_CTR_REG = reg;

	err = i2c_wait_for_completion();
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	err = i2c_read_fifo(data, length);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	goto cleanup;

	cleanup:
		i2c_reset_fifo();
		i2c_clear_interrupts();
		return err;
}

rb_i2c_err_t rb_i2c_write_read(uint8_t device_addr, 
								const uint8_t *write_data, 
								uint16_t write_len, 
								uint8_t *read_data, 
								uint16_t read_len)
{
	if (device_addr > 127U)
		return RB_I2C_INVALID_ADDR;

	if (write_data == NULL ||
		read_data == NULL ||
		write_len == 0U ||
		read_len == 0U ||
		(write_len + 2U) > RB_I2C_FIFO_CAPACITY ||
		read_len > RB_I2C_FIFO_CAPACITY)
		return RB_I2C_INVALID_ARG;

	assert(device_addr <= 127U &&
			write_data != NULL &&
			read_data != NULL &&
			write_len > 0U &&
			read_len > 0U &&
			(write_len + 2U) <= RB_I2C_FIFO_CAPACITY &&
			read_len <= RB_I2C_FIFO_CAPACITY);

	i2c_reset_fifo();
	i2c_clear_interrupts();

	i2c_write_start_command(0U);
	i2c_write_write_command(1U, (uint8_t)(write_len + 1U));

	i2c_write_start_command(2U);
	i2c_write_write_command(3U, 1U);

	if (read_len > 1U){
		i2c_write_read_command(4U, (uint8_t)(read_len - 1U), 0U);
		i2c_write_read_command(5U, 1U, 1U);
		i2c_write_stop_command(6U);
	}
	else {
		i2c_write_read_command(4U, 1U, 1U);
		i2c_write_stop_command(5U);
	}

	rb_i2c_err_t err;
	uint8_t addr_write = (uint8_t)(device_addr << 1U);
	uint8_t addr_read = (uint8_t)((device_addr << 1U) | 1U);

	err = i2c_write_fifo(&addr_write, 1U);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	err = i2c_write_fifo(write_data, write_len);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	err = i2c_write_fifo(&addr_read, 1U);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	uint32_t reg = RB_I2C_CTR_REG;
	reg |= RB_I2C_CONF_UPGATE_MASK;
	RB_I2C_CTR_REG = reg;
	reg |= RB_I2C_TRANS_START_MASK;
	RB_I2C_CTR_REG = reg;

	err = i2c_wait_for_completion();
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	err = i2c_read_fifo(read_data, read_len);
	if (err != RB_I2C_NO_ERR)
		goto cleanup;

	goto cleanup;

	cleanup:
		i2c_reset_fifo();
		i2c_clear_interrupts();
		return err;
}