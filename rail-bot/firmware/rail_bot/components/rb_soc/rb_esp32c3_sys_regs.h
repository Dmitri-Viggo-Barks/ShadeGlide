#ifndef RB_ESP32C3_SYS_REGS_H
#define RB_ESP32C3_SYS_REGS_H

/* 
This register header file does not contain all system
registers. The registers, fields, and other macros in
this header only contains registers and their fields
relevant to the I2C peripheral configured in the I2C
driver. 
*/

#include <stdint.h>


// Base Address

#define RB_SYSTEM_REGISTERS_BASE_ADDR				0x600C0000U



// OFFSETS

// Peripheral Clock Control Registers
#define RB_SYSTEM_PERIP_CLK_EN0_REG_OFFSET			0x0010U
#define RB_SYSTEM_PERIP_RST_EN0_REG_OFFSET			0x0018U



// FIELD POSITIONS

// SYSTEM_PERIP_CLK_EN0_REG
#define RB_SYSTEM_EXT0_CLK_EN_FIELDPOS				7U

// SYSTEM_PERIP_RST_EN0_REG
#define RB_SYSTEM_EXT0_RST_FIELDPOS					7U



// Bitmasks

// SYSTEM_PERIP_CLK_EN0_REG
#define RB_SYSTEM_EXT0_CLK_EN_MASK					(1U << RB_SYSTEM_EXT0_CLK_EN_FIELDPOS)

// SYSTEM_PERIP_RST_EN0_REG
#define RB_SYSTEM_EXT0_RST_MASK						(1U << RB_SYSTEM_EXT0_RST_FIELDPOS)



// Register Config-Set
#define RB_SYS_REG32(rb_sys_addr)					(*(volatile uint32_t *)(uintptr_t)(rb_sys_addr))



// Register Access

// Peripheral Clock Control Registers
#define RB_SYSTEM_PERIP_CLK_EN0_REG					RB_SYS_REG32(RB_SYSTEM_REGISTERS_BASE_ADDR + RB_SYSTEM_PERIP_CLK_EN0_REG_OFFSET)
#define RB_SYSTEM_PERIP_RST_EN0_REG					RB_SYS_REG32(RB_SYSTEM_REGISTERS_BASE_ADDR + RB_SYSTEM_PERIP_RST_EN0_REG_OFFSET)



#endif