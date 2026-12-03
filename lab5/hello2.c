// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_AUTHOR("Viktoriia Pavliuk <pavliuk.viktoriia@lll.kpi.ua>");
MODULE_DESCRIPTION("Lab 5: Module hello2 - parameter handling and caller");
MODULE_LICENSE("Dual BSD/GPL");

static uint count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to call print_hello()");

static int __init hello2_init(void)
{
	uint i;

	if (count > 10) {
		pr_err("hello2: count=%u > 10\n", count);
		return -EINVAL;
	}

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello2: count=%u is 0 or in [5..10]\n", count);

	for (i = 0; i < count; i++)
		print_hello();

	pr_info("hello2: module loaded\n");
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
