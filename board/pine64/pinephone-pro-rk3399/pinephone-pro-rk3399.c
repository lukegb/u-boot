// SPDX-License-Identifier: GPL-2.0+

#include <spl_gpio.h>
#include <linux/delay.h>
#include <asm/arch-rockchip/gpio.h>

#ifdef CONFIG_XPL_BUILD

#define GPIO3_BASE	0xff788000
#define GPIO4_BASE	0xff790000

void setup_gpio_pins(void)
{
	struct rockchip_gpio_regs * const gpio4 = (void *)GPIO4_BASE;

	/* BROM leaves GPIO4_PD3 enabled as output for some unknown reason,
	 * and this breaks kernel expectations. (STK3311 probe on PPP).
	 * Set GPIO4_PD3 to input direction. */
	spl_gpio_input(gpio4, GPIO(BANK_D, 3));
}

void led_setup(void)
{
	struct rockchip_gpio_regs * const gpio3 = (void *)GPIO3_BASE;
	struct rockchip_gpio_regs * const gpio4 = (void *)GPIO4_BASE;

	// Light up the red LED
	// <&gpio4 RK_PD2 GPIO_ACTIVE_HIGH>;
	spl_gpio_output(gpio4, GPIO(BANK_D, 2), 1);

	// Vibrate ASAP
	// <&gpio3 RK_PB1 GPIO_ACTIVE_HIGH>;
	spl_gpio_output(gpio3, GPIO(BANK_B, 1), 1);
	mdelay(400); // 0.4s
	spl_gpio_output(gpio3, GPIO(BANK_B, 1), 0);
}

#endif
