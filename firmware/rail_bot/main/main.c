#include "rb_bsp_init.h"
#include "rb_config.h"
#include "rb_gpio_driver.h"



#include "freertos/FreeRTOS.h"
#include "freertos/task.h"



void app_main(void){
	rb_gpio_err_t err = rb_bsp_init();

	if (err != RB_GPIO_NO_ERR){
		/*
		BSP initialization failure behavior, don't proceed with
		the normal application behavior unless this check is aight
		*/
		return;
	}

	while (1){
		rb_gpio_set_level(BOT_STATLED_GPIO, RB_GPIO_HIGH);
		vTaskDelay(pdMS_TO_TICKS(1000));

		rb_gpio_set_level(BOT_STATLED_GPIO, RB_GPIO_LOW);
		vTaskDelay(pdMS_TO_TICKS(1000));
	}
}