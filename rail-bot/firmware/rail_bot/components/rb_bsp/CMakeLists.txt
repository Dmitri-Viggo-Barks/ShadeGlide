idf_component_register(
    SRCS 
        "rb_bsp_init.c"

    INCLUDE_DIRS 
        "."

    REQUIRES
        rb_gpio_driver
        # rb_i2c_driver


    # PRIV_REQUIRES
    #     rb_gpio_driver
    #     rb_i2c_driver
)