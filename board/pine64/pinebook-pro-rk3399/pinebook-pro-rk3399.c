// SPDX-License-Identifier: GPL-2.0+

#include <spl_gpio.h>
#include <linux/delay.h>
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

#define GPIO1_BASE	0xff730000

void setup_gpio_pins(void)
{
	struct rockchip_gpio_regs * const gpio1 = (void *)GPIO1_BASE;

	// Turns the display power supply off
	// It is `always-on` in DT, but a `reboot` will not turn it off.
	// When turned on at boot, the current implementation doesn't play well.
	// <&gpio1 RK_PC6 GPIO_ACTIVE_HIGH>;
	spl_gpio_output(gpio1, GPIO(BANK_C, 6), 0);
}

#endif
