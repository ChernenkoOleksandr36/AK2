// SPDX-License-Identifier: Dual BSD/GPL
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/errno.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/types.h>

#include "hello1.h"

MODULE_AUTHOR("Oleksandr Chernenko");
MODULE_DESCRIPTION("Hello, world kernel module - part 2 (Lab 5)");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int repeat = 1;
module_param(repeat, uint, 0444);
MODULE_PARM_DESC(repeat,
		 "Number of times to call print_hello() (default: 1)");

static int __init hello2_init(void)
{
	unsigned int i;
	int ret;

	if (repeat > 10) {
		pr_err("Invalid repeat value %u: must not exceed 10\n", repeat);
		return -EINVAL;
	}

	if (repeat == 0 || (repeat >= 5 && repeat <= 10))
		pr_warn("Warning: unusual repeat value %u\n", repeat);

	for (i = 0; i < repeat; i++) {
		ret = print_hello();
		if (ret)
			return ret;
	}

	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("Module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
