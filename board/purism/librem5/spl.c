/*
 * Copyright 2017 NXP
 * Copyright 2017 EmCraft Systems
 *
 * SPDX-License-Identifier:	GPL-2.0+
 */

#include <common.h>
#include <spl.h>
#include <asm/io.h>
#include <errno.h>
#include <asm/io.h>
#include <asm/imx-common/iomux-v3.h>
#include <asm/arch/ddr_memory_map.h>
#include <asm/arch/imx8mq_pins.h>
#include <asm/arch/sys_proto.h>
#include <power/pmic.h>
#include <power/bd71837.h>
#include <asm/arch/clock.h>
#include <asm/imx-common/gpio.h>
#include <asm/imx-common/mxc_i2c.h>
#include <asm-generic/unaligned.h>
#include <fsl_esdhc.h>
#include <mmc.h>
#include <nand.h>
#include <dwc3-uboot.h>
#include <usb.h>
#include <g_dnl.h>
#include <sdp.h>

#include "ddr/lpddr4_3gb/ddr.h"

DECLARE_GLOBAL_DATA_PTR;

extern int spl_mmc_find_device(struct mmc **mmcp, u32 boot_device);

void spl_dram_init(void)
{
	/* ddr init */
	ddr_init();
        udelay(100000);
        if(0)
        {
            volatile u32 *addrA = (u32 *)0x40000000;

            volatile u32 *addrB = (u32 *)0x50000000;

            volatile u32 *addr;

            for(addr = addrA; addr < addrB; addr++){
                //*addr = addr;
                writel((u64)addr, addr);
            }


            //writel((uint32_t)0, (uint32_t)0x40100000);

            for(addr = addrA; addr < addrB; addr++){
                //readl((uint32_t)addr):
                //if(*addr != (uint32_t)addr)
                if(readl((u64)addr) != (u64)addr)
                {
                    printf(".................. addr check fail at 0x%llx \n",
			   (u64)addr);
                    while(1);
                }
            }

            printf(".................. 256M addr check pass \n");
        }


}

#define I2C_PAD_CTRL	(PAD_CTL_DSE6 | PAD_CTL_HYS)
#define PC MUX_PAD_CTRL(I2C_PAD_CTRL)
struct i2c_pads_info i2c_pad_info1 = {
	.scl = {
		.i2c_mode = IMX8MQ_PAD_I2C1_SCL__I2C1_SCL | PC,
		.gpio_mode = IMX8MQ_PAD_I2C1_SCL__GPIO5_IO14 | PC,
		.gp = IMX_GPIO_NR(5, 14),
	},
	.sda = {
		.i2c_mode = IMX8MQ_PAD_I2C1_SDA__I2C1_SDA | PC,
		.gpio_mode = IMX8MQ_PAD_I2C1_SDA__GPIO5_IO15 | PC,
		.gp = IMX_GPIO_NR(5, 15),
	},
};

#define USDHC1_PWR_GPIO IMX_GPIO_NR(2, 10)
#define USDHC2_PWR_GPIO IMX_GPIO_NR(2, 19)

int board_mmc_getcd(struct mmc *mmc)
{
	struct fsl_esdhc_cfg *cfg = (struct fsl_esdhc_cfg *)mmc->priv;
	int ret = 0;

	switch (cfg->esdhc_base) {
	case USDHC1_BASE_ADDR:
		ret = 1;
		break;
	case USDHC2_BASE_ADDR:
		ret = 1;
		return ret;
	}

	return 1;
}

#define USDHC1_PAD_CTRL	(PAD_CTL_DSE6 | PAD_CTL_HYS | PAD_CTL_PUE | \
			 PAD_CTL_FSEL1)
#define USDHC0_PAD_CTRL	(PAD_CTL_DSE6 | PAD_CTL_HYS | PAD_CTL_PUE | \
			 PAD_CTL_FSEL0)
#define USDHC_GPIO_PAD_CTRL (PAD_CTL_PUE | PAD_CTL_DSE1)

static iomux_v3_cfg_t const usdhc1_pads[] = {
	IMX8MQ_PAD_SD1_CLK__USDHC1_CLK | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_CMD__USDHC1_CMD | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA0__USDHC1_DATA0 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA1__USDHC1_DATA1 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA2__USDHC1_DATA2 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA3__USDHC1_DATA3 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA4__USDHC1_DATA4 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA5__USDHC1_DATA5 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA6__USDHC1_DATA6 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_DATA7__USDHC1_DATA7 | MUX_PAD_CTRL(USDHC0_PAD_CTRL),
	IMX8MQ_PAD_SD1_RESET_B__GPIO2_IO10 | MUX_PAD_CTRL(USDHC_GPIO_PAD_CTRL),
};

static iomux_v3_cfg_t const usdhc2_pads[] = {
	IMX8MQ_PAD_SD2_CLK__USDHC2_CLK | MUX_PAD_CTRL(USDHC0_PAD_CTRL), /* 0xd6 */
	IMX8MQ_PAD_SD2_CMD__USDHC2_CMD | MUX_PAD_CTRL(USDHC0_PAD_CTRL), /* 0xd6 */
	IMX8MQ_PAD_SD2_DATA0__USDHC2_DATA0 | MUX_PAD_CTRL(USDHC0_PAD_CTRL), /* 0xd6 */
	IMX8MQ_PAD_SD2_DATA1__USDHC2_DATA1 | MUX_PAD_CTRL(USDHC0_PAD_CTRL), /* 0xd6 */
	IMX8MQ_PAD_SD2_DATA2__USDHC2_DATA2 | MUX_PAD_CTRL(USDHC0_PAD_CTRL), /* 0x16 */
	IMX8MQ_PAD_SD2_DATA3__USDHC2_DATA3 | MUX_PAD_CTRL(USDHC0_PAD_CTRL), /* 0xd6 */
	IMX8MQ_PAD_GPIO1_IO04__USDHC2_VSELECT | MUX_PAD_CTRL(USDHC1_PAD_CTRL),
	IMX8MQ_PAD_SD2_RESET_B__GPIO2_IO19 | MUX_PAD_CTRL(USDHC_GPIO_PAD_CTRL),
};

static struct fsl_esdhc_cfg usdhc_cfg[2] = {
	{USDHC1_BASE_ADDR, 0, 8},
	{USDHC2_BASE_ADDR, 0, 4},
};

int board_mmc_init(bd_t *bis)
{
	int i, ret;
	/*
	 * According to the board_mmc_init() the following map is done:
	 * (U-Boot device node)    (Physical Port)
	 * mmc0                    USDHC1
	 * mmc1                    USDHC2
	 */
	for (i = 0; i < CONFIG_SYS_FSL_USDHC_NUM; i++) {
		printf( "Initializing FSL USDHC port %d\n", i );
		switch (i) {
		case 0:
			usdhc_cfg[0].sdhc_clk = mxc_get_clock(USDHC1_CLK_ROOT);
			imx_iomux_v3_setup_multiple_pads(
				usdhc1_pads, ARRAY_SIZE(usdhc1_pads));
			gpio_request(USDHC1_PWR_GPIO, "usdhc1_reset");
			gpio_direction_output(USDHC1_PWR_GPIO, 0);
			udelay(500);
			gpio_direction_output(USDHC1_PWR_GPIO, 1);
			break;
		case 1:
			usdhc_cfg[1].sdhc_clk = mxc_get_clock(USDHC2_CLK_ROOT);
			imx_iomux_v3_setup_multiple_pads(
				usdhc2_pads, ARRAY_SIZE(usdhc2_pads));
			gpio_request(USDHC2_PWR_GPIO, "usdhc2_reset");
			gpio_direction_output(USDHC2_PWR_GPIO, 0);
			udelay(500);
			gpio_direction_output(USDHC2_PWR_GPIO, 1);
			break;
		default:
			printf("Warning: you configured more USDHC controllers"
				"(%d) than supported by the board\n", i + 1);
			return -EINVAL;
		}

		ret = fsl_esdhc_initialize(bis, &usdhc_cfg[i]);
		if (ret) {
			printf( "fsl_esdhc_initialize failed\n" );
			return ret;
		}
	}

	return 0;
}

#ifdef CONFIG_POWER
#define PWR_EN IMX_GPIO_NR(1, 8)
#define HAPTIC_nEN IMX_GPIO_NR(5, 4)
#define IMU_INT IMX_GPIO_NR(3, 19)
#define TS_INT IMX_GPIO_NR(3, 0)
static iomux_v3_cfg_t const pwr_en_pads[] = {
	IMX8MQ_PAD_GPIO1_IO08__GPIO1_IO8 | MUX_PAD_CTRL(PAD_CTL_DSE6 | PAD_CTL_FSEL0),
	IMX8MQ_PAD_SPDIF_RX__GPIO5_IO4 | MUX_PAD_CTRL(PAD_CTL_DSE6 | PAD_CTL_FSEL1),
	IMX8MQ_PAD_SAI5_RXFS__GPIO3_IO19 | MUX_PAD_CTRL(PAD_CTL_FSEL5),
	IMX8MQ_PAD_NAND_ALE__GPIO3_IO0 | MUX_PAD_CTRL(PAD_CTL_FSEL5),
};

/*
 * set some safe defaults for the battery charger 
 */
void init_charger_bq25896(void)
{
	u8 val;

	/* limit the charge current to 1.6A */
	i2c_reg_write(0x6b, 0x04, 0x19);

	/* limit the VINDPM to 3.9V  */
	i2c_reg_write(0x6b, 0x0d, 0x8d);

	/* set the max voltage to 4.912V */
	val = i2c_reg_read(0x6b, 0x6);
	val = (val & ~0xFC) | 0x16 << 2;
	i2c_reg_write(0x6b, 0x6, val);
}

#define LDO_VOLT_EN                     (1 << 6)
#define I2C_PMIC	0
int power_init_board(void)
{
	struct pmic *p;
	int ldo[] = {BD71837_LDO5_VOLT, BD71837_LDO6_VOLT,
		     BD71837_LDO7_VOLT};
	u32 val;
	int i, rv;

	/*
	 * Init PMIC
	 */
	rv = power_bd71837_init(CONFIG_POWER_BD71837_I2C_BUS);
	if (rv) {
		printf("%s: power_bd71837_init(%d) error %d\n", __func__,
			CONFIG_POWER_BD71837_I2C_BUS, rv);
		goto out;
	}

	p = pmic_get("BD71837");
	if (!p) {
		printf("%s: pmic_get(%s) failed\n", __func__, BD71837_REGULATOR_DRIVER);
		rv = -ENODEV;
		goto out;
	}

	rv = pmic_probe(p);
	if (rv) {
		printf("%s: pmic_probe() error %d\n", __func__, rv);
		goto out;
	}

	/*
	 * Unlock all regs
	 */
	pmic_reg_write(p, BD71837_REGLOCK, 0);

	/*
	 * Reconfigure default voltages:
	 * - BUCK3: VDD_GPU_0V9 (1.00 -> 0.90)
	 * - BUCK4: VDD_VPU_0V9 (1.00 -> 0.90)
	 */
	pmic_reg_write(p, BD71837_BUCK3_VOLT_RUN, 0x14);
	pmic_reg_write(p, BD71837_BUCK4_VOLT_RUN, 0x14);

	/*
	 * Enable PHYs voltages: LDO5-7
	 */
	for (i = 0; i < ARRAY_SIZE(ldo); i++) {
		rv = pmic_reg_read(p, ldo[i], &val);
		if (rv) {
			printf("%s: pmic_read(%x) error %d\n", __func__,
				ldo[i], rv);
			continue;
		}

		pmic_reg_write(p, ldo[i], val | LDO_VOLT_EN);
	}

	imx_iomux_v3_setup_multiple_pads(pwr_en_pads, ARRAY_SIZE(pwr_en_pads));

	/* set IMU_INT as input */
	gpio_request(IMU_INT, "imu_int");
	gpio_direction_input(IMU_INT);

	/* set TS_INT as input */
	gpio_request(TS_INT, "ts_int");
	gpio_direction_output(TS_INT, 0);

	/* disable the haptic motor */
	gpio_request(HAPTIC_nEN, "haptic_en");
	gpio_direction_output(HAPTIC_nEN, 1);

	gpio_request(PWR_EN, "pwr_en");
	gpio_direction_output(PWR_EN, 1);

	udelay(500);

	rv = 0;
out:
	return rv;
}
#endif

extern int board_ecspi_init(void);

#define KEY_VOL_UP IMX_GPIO_NR(4, 21)
#define KEY_VOL_DOWN IMX_GPIO_NR(4, 22)

#define VOL_PAD_CTRL (PAD_CTL_HYS | PAD_CTL_PUE | PAD_CTL_FSEL5)
	
static iomux_v3_cfg_t const vol_pads[] = {
	IMX8MQ_PAD_SAI2_RXFS__GPIO4_IO21 | VOL_PAD_CTRL,
	IMX8MQ_PAD_SAI2_RXC__GPIO4_IO22 | VOL_PAD_CTRL,
};

void spl_board_init(void)
{
	int ret, index = 0;

	imx_iomux_v3_setup_multiple_pads(vol_pads, ARRAY_SIZE(vol_pads));

	udelay(100);

	gpio_request(KEY_VOL_DOWN, "key_vol_down");
	gpio_direction_input(KEY_VOL_DOWN);

	puts("Checking keys\n");

	if (gpio_get_value(KEY_VOL_DOWN) == 0) {
		puts("Vol down pressed\n");
#ifdef CONFIG_SPL_USB_SDP_SUPPORT 
		spl_sdp_load_image( NULL, NULL );
#else
		setenv("bootcmd", "fastboot 0");
#endif
	}

#ifndef CONFIG_SPL_USB_SDP_SUPPORT 
	/* Serial download mode */
	if (is_usb_boot()) {
		puts("Back to ROM, SDP\n");
		restore_boot_params();
	}

#endif
	puts("Normal Boot\n");
}

#ifdef CONFIG_SPL_LOAD_FIT
int board_fit_config_name_match(const char *name)
{
	/* Just empty function now - can't decide what to choose */
	debug("%s: %s\n", __func__, name);

	return 0;
}
#endif

#ifdef CONFIG_USB_TCPC
struct tcpc_port port;
struct tcpc_port_config port_config = {
	.i2c_bus = 0,
	.addr = 0x52,
	.port_type = TYPEC_PORT_UFP,
	.max_snk_mv = 20000,
	.max_snk_ma = 3000,
	.max_snk_mw = 15000,
	.op_snk_mv = 9000,
};

#define USB_TYPEC_SEL IMX_GPIO_NR(3, 15)

static iomux_v3_cfg_t ss_mux_gpio[] = {
	IMX8MQ_PAD_NAND_RE_B__GPIO3_IO15 | MUX_PAD_CTRL(NO_PAD_CTRL),
};

void ss_mux_select(enum typec_cc_polarity pol)
{
	if (pol == TYPEC_POLARITY_CC1)
		gpio_direction_output(USB_TYPEC_SEL, 1);
	else
		gpio_direction_output(USB_TYPEC_SEL, 0);
}

static int setup_typec(void)
{
	int ret;

	imx_iomux_v3_setup_multiple_pads(ss_mux_gpio, ARRAY_SIZE(ss_mux_gpio));
	gpio_request(USB_TYPEC_SEL, "typec_sel");

	ret = tcpc_init(&port, port_config, &ss_mux_select);
	if (ret) {
		printf("%s: tcpc init failed, err=%d\n",
		       __func__, ret);
	}

	return ret;
}
#endif

static int sdp_mmc_init(void)
{
	struct mmc *mmc = NULL;
	int err = 0;

	err = spl_mmc_find_device(&mmc, BOOT_DEVICE_MMC1);
	if (err)
		return err;

	err = mmc_init(mmc);
	if (err) {
		printf("spl: mmc_init failed: %d\n", err);
	}

	return 0;
}

void board_init_f(ulong dummy)
{
	int ret;

	/* Clear global data */
	memset((void *)gd, 0, sizeof(gd_t));

	arch_cpu_init();

	board_early_init_f();

	timer_init();

	preloader_console_init();

	/* Clear the BSS. */
	memset(__bss_start, 0, __bss_end - __bss_start);

	ret = spl_init();
	if (ret) {
		debug("spl_init() failed: %d\n", ret);
		hang();
	}

	enable_tzc380();

	printf( "Initializing Charger\n" );

	setup_i2c(0, CONFIG_SYS_I2C_SPEED, 0x7f, &i2c_pad_info1);

	power_init_board();

	init_charger_bq25896();

	/* initialize this for M4 even if u-boot doesn't have SF_CMD */
	printf( "Initializing ECSPI bus\n" );
	board_ecspi_init();

	printf( "Initializing DDR\n" );

	/* DDR initialization */
	spl_dram_init();

	if( is_usb_boot() ) {
		printf( "MMC init\n" );
		sdp_mmc_init();
	}

	printf( "Board init\n" );
	board_init_r(NULL, 0);

}

