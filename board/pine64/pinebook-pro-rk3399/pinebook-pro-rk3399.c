// SPDX-License-Identifier: GPL-2.0+

#include <spl_gpio.h>
#include <asm/arch-rockchip/gpio.h>

#ifdef CONFIG_XPL_BUILD

#define GPIO0_BASE	0xff720000

void led_setup(void)
{
	struct rockchip_gpio_regs * const gpio0 = (void *)GPIO0_BASE;

	// Light up the red LED
	// <&gpio0 RK_PA2 GPIO_ACTIVE_HIGH>;
	spl_gpio_output(gpio0, GPIO(BANK_A, 2), 1);
	// Turn off green LED (from kept reboot state)
	// <&gpio0 RK_PB3 GPIO_ACTIVE_HIGH>;
	spl_gpio_output(gpio0, GPIO(BANK_B, 3), 0);
}

#endif
