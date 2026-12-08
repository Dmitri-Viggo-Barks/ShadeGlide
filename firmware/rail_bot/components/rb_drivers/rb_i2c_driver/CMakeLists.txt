idf_component_register(
    SRCS 
        "rb_i2c_driver.c"
    
    INCLUDE_DIRS 
        "."
    
    PRIV_REQUIRES
        rb_soc
        rb_gpio_driver
)