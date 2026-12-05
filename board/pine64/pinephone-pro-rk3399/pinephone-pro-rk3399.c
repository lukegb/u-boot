// SPDX-License-Identifier: GPL-2.0+

#include <dm.h>
#include <spl_gpio.h>
#include <stdio.h>
#include <linux/delay.h>
#include <asm/arch-rockchip/gpio.h>
#include <power/rk8xx_pmic.h>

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
#else

static void pinephone_pro_init(void)
{
	struct udevice *pmic;
	int ret;

	printf("Initializing Pinephone Pro charger\n");

	ret = uclass_first_device_err(UCLASS_PMIC, &pmic);
	if (ret) {
		printf("ERROR: PMIC not found! (%d)\n", ret);
		return;
	}

	/*
	 * Raise input current limit to 1.5A, which is a standard CDC charger
	 * allowance.
	 */
	ret = rk818_spl_configure_usb_input_current(pmic, 1500);
	if (ret)
		printf("ERROR: Input current limit setup failed!\n");

	/*
	 * Close charger when USB lower then 3.26V
	 */
	rk818_spl_configure_usb_chrg_shutdown(pmic, 3260000);

	/*
	 * Check battery voltage and wait until it's in bootable state.
	 */
	//TODO:
	rk818_wait_battery(pmic);
}

void pmic_setup(void)
{
	if (of_machine_is_compatible("pine64,pinephone-pro"))
		pinephone_pro_init();
}

#endif
