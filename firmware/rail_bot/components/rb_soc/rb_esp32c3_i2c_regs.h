#ifndef RB_ESP32C3_I2C_REGS_H
#define RB_ESP32C3_I2C_REGS_H

#include <stdint.h>


// Base Address
#define I2C_CONTROLLER_BASE_ADDR			0x60013000U



// Offsets




// x Field Positions




// x Bitmasks



// Register Config-Set
#define REG32(addr)							(*(volatile uint32_t *)(uintptr_t)(addr))


#endif