#
# Copyright 2016 Freescale Semiconductor
#
# SPDX-License-Identifier:      GPL-2.0+
#

obj-y += imx8m_som.o

ifdef CONFIG_SPL_BUILD
obj-y += spl.o
obj-y += ddr/lpddr4_3gb/ddr_init.o ddr/lpddr4_3gb/ddrphy_train.o \
	 ddr/lpddr4_3gb/helper.o
endif
