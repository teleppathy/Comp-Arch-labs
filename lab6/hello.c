// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/bug.h>

MODULE_AUTHOR("Viktoriia Pavliuk <pavliuk.viktoriia@lll.kpi.ua>");
MODULE_DESCRIPTION("Lab 6: Kernel debugging with BUG_ON, Oops and objdump/gdb");
MODULE_LICENSE("Dual BSD/GPL");

static uint count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to print Hello, world!");

struct hello_event {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(event_list);

static noinline void add_to_list(struct list_head *node)
{
	list_add_tail(node, &event_list);
}

static int __init hello_init(void)
{
	uint i;
	struct hello_event *item;

	BUG_ON(count > 10);

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello: count=%u is 0 or in [5..10]\n", count);

	for (i = 0; i < count; i++) {
		if (i == 4)
			item = NULL;
		else
			item = kmalloc(sizeof(*item), GFP_KERNEL);

		item->time = ktime_get();
		add_to_list(&item->list);
		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *item, *tmp;

	list_for_each_entry_safe(item, tmp, &event_list, list) {
		pr_info("hello: time = %lld ns\n", ktime_to_ns(item->time));
		list_del(&item->list);
		kfree(item);
	}
}

module_init(hello_init);
module_exit(hello_exit);
