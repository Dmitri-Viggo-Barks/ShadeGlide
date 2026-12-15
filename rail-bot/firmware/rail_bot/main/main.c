#include "rb_bsp_init.h"
#include "rb_config.h"
#include "rb_gpio_driver.h"
#include "rb_i2c_driver.h"



#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


void app_main(void){
	rb_gpio_err_t err = rb_bsp_init();

	if (err != RB_GPIO_NO_ERR){
		while (1){
			rb_gpio_set_level(RB_STATLED_GPIO, RB_GPIO_HIGH);
			vTaskDelay(pdMS_TO_TICKS(5000));

			rb_gpio_set_level(RB_STATLED_GPIO, RB_GPIO_LOW);
			vTaskDelay(pdMS_TO_TICKS(500));
		}
	}

	rb_i2c_err_t i2c_err = rb_i2c_init(RB_I2C_SCL_GPIO, RB_I2C_SDA_GPIO, RB_I2C_SCL_FREQ_100KHZ);


	
	if (i2c_err != RB_I2C_NO_ERR){
		while (1){
			rb_gpio_set_level(RB_STATLED_GPIO, RB_GPIO_HIGH);
			vTaskDelay(pdMS_TO_TICKS(250));

			rb_gpio_set_level(RB_STATLED_GPIO, RB_GPIO_LOW);
			vTaskDelay(pdMS_TO_TICKS(250));
		}
	}

	while (1){
		rb_gpio_set_level(RB_STATLED_GPIO, RB_GPIO_HIGH);
		vTaskDelay(pdMS_TO_TICKS(2000));

		rb_gpio_set_level(RB_STATLED_GPIO, RB_GPIO_LOW);
		vTaskDelay(pdMS_TO_TICKS(1000));
	}
	return;
}