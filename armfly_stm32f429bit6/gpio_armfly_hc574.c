/*
 * Copyright (c) 2026 Armfly
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT armfly_fmc_hc574_gpio

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gpio/gpio_utils.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/sys_io.h>
#include <zephyr/sys/util.h>

/*
	ADDR = 0x6400 0000
	D0  - GPRS_RERM_ON
	D1  - GPRS_RESET
	D2  - NRF24L01_CE
	D3  - NRF905_TX_EN
	D4  - NRF905_TRX_CE/VS1053_XDCS
	D5  - NRF905_PWR_UP
	D6  - ESP8266_G0
	D7  - ESP8266_G2
	
	D8  - LED1
	D9  - LED2
	D10 - LED3
	D11 - LED4
	D12 - TP_NRST
	D13 - AD7606_OS0
	D14 - AD7606_OS1
	D15 - AD7606_OS2
	
	D16  - Y50_0
	D17  - Y50_1
	D18  - Y50_2
	D19  - Y50_3
	D20  - Y50_4
	D21  - Y50_5
	D22  - Y50_6
	D23  - Y50_7	

	D24  - AD7606_RESET
	D25  - AD7606_RAGE
	D26  - Y33_2
	D27  - Y33_3
	D28  - Y33_4
	D29  - Y33_5
	D30  - Y33_6
	D31  - Y33_7				
*/
#define ARMFLY_HC574_RESET_VALUE \
	(BIT(2) | BIT(4) | BIT(8) | BIT(9) | BIT(10) | BIT(11))

struct armfly_hc574_config {
	struct gpio_driver_config common;
	uintptr_t base;
};

struct armfly_hc574_data {
	struct gpio_driver_data common;

	struct k_spinlock lock;
	uint32_t output;
};

static inline bool armfly_hc574_pin_valid(const struct armfly_hc574_config *config,
					  gpio_pin_t pin)
{
	if (pin >= 32U) {
		return false;
	}

	return (BIT(pin) & config->common.port_pin_mask) != 0U;
}

static inline void armfly_hc574_write(const struct device *dev, uint32_t value)
{
	const struct armfly_hc574_config *config = dev->config;
	struct armfly_hc574_data *data = dev->data;

	if (data->output == value) {
		return;
	}

	data->output = value;
	sys_write32(value, config->base);
}

static int armfly_hc574_pin_configure(const struct device *dev,
				      gpio_pin_t pin,
				      gpio_flags_t flags)
{
	const struct armfly_hc574_config *config = dev->config;
	struct armfly_hc574_data *data = dev->data;
	k_spinlock_key_t key;

	if (!armfly_hc574_pin_valid(config, pin)) {
		return -EINVAL;
	}

	if ((flags & GPIO_INPUT) != 0U) {
		return -ENOTSUP;
	}

	if ((flags & GPIO_OUTPUT) == 0U) {
		return -ENOTSUP;
	}

	if ((flags & (GPIO_SINGLE_ENDED | GPIO_OPEN_DRAIN | GPIO_OPEN_SOURCE |
		      GPIO_PULL_UP | GPIO_PULL_DOWN)) != 0U) {
		return -ENOTSUP;
	}

	key = k_spin_lock(&data->lock);

	if ((flags & GPIO_OUTPUT_INIT_HIGH) != 0U) {
		armfly_hc574_write(dev, data->output | BIT(pin));
	} else if ((flags & GPIO_OUTPUT_INIT_LOW) != 0U) {
		armfly_hc574_write(dev, data->output & ~BIT(pin));
	}

	k_spin_unlock(&data->lock, key);

	return 0;
}

static int armfly_hc574_port_get_raw(const struct device *dev,
				     gpio_port_value_t *value)
{
	struct armfly_hc574_data *data = dev->data;
	k_spinlock_key_t key;

	key = k_spin_lock(&data->lock);
	*value = data->output;
	k_spin_unlock(&data->lock, key);

	return 0;
}

static int armfly_hc574_port_set_masked_raw(const struct device *dev,
					    gpio_port_pins_t mask,
					    gpio_port_value_t value)
{
	const struct armfly_hc574_config *config = dev->config;
	struct armfly_hc574_data *data = dev->data;
	k_spinlock_key_t key;
	uint32_t new_value;

	mask &= config->common.port_pin_mask;

	key = k_spin_lock(&data->lock);
	new_value = (data->output & ~mask) | (value & mask);
	armfly_hc574_write(dev, new_value);
	k_spin_unlock(&data->lock, key);

	return 0;
}

static int armfly_hc574_port_set_bits_raw(const struct device *dev,
					  gpio_port_pins_t pins)
{
	return armfly_hc574_port_set_masked_raw(dev, pins, pins);
}

static int armfly_hc574_port_clear_bits_raw(const struct device *dev,
					    gpio_port_pins_t pins)
{
	return armfly_hc574_port_set_masked_raw(dev, pins, 0U);
}

static int armfly_hc574_port_toggle_bits(const struct device *dev,
					 gpio_port_pins_t pins)
{
	const struct armfly_hc574_config *config = dev->config;
	struct armfly_hc574_data *data = dev->data;
	k_spinlock_key_t key;
	uint32_t new_value;

	pins &= config->common.port_pin_mask;

	key = k_spin_lock(&data->lock);
	new_value = data->output ^ pins;
	armfly_hc574_write(dev, new_value);
	k_spin_unlock(&data->lock, key);

	return 0;
}

static int armfly_hc574_init(const struct device *dev)
{
#if DT_NODE_HAS_STATUS(DT_NODELABEL(fmc_norsram), okay)
	const struct device *memc = DEVICE_DT_GET(DT_NODELABEL(fmc_norsram));

	if (!device_is_ready(memc)) {
		return -ENODEV;
	}
#endif

	armfly_hc574_write(dev, ARMFLY_HC574_RESET_VALUE);

	return 0;
}

static DEVICE_API(gpio, armfly_hc574_driver_api) = {
	.pin_configure = armfly_hc574_pin_configure,
	.port_get_raw = armfly_hc574_port_get_raw,
	.port_set_masked_raw = armfly_hc574_port_set_masked_raw,
	.port_set_bits_raw = armfly_hc574_port_set_bits_raw,
	.port_clear_bits_raw = armfly_hc574_port_clear_bits_raw,
	.port_toggle_bits = armfly_hc574_port_toggle_bits,
};

#define ARMFLY_HC574_INIT(inst)						\
	static struct armfly_hc574_data armfly_hc574_data_##inst;		\
	static const struct armfly_hc574_config armfly_hc574_config_##inst = { \
		.common = GPIO_COMMON_CONFIG_FROM_DT_INST(inst),		\
		.base = DT_INST_REG_ADDR(inst),				\
	};								\
	DEVICE_DT_INST_DEFINE(inst,					\
			      armfly_hc574_init,			\
			      NULL,					\
			      &armfly_hc574_data_##inst,		\
			      &armfly_hc574_config_##inst,		\
			      POST_KERNEL,				\
			      CONFIG_GPIO_INIT_PRIORITY,		\
			      &armfly_hc574_driver_api);

DT_INST_FOREACH_STATUS_OKAY(ARMFLY_HC574_INIT)