// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Viktoriia Pavliuk <pavliuk.viktoriia@lll.kpi.ua>");
MODULE_DESCRIPTION("Lab 5: Module hello1 - list management and exported print_hello");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_event {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(event_list);

void print_hello(void)
{
	struct hello_event *item;

	item = kmalloc(sizeof(*item), GFP_KERNEL);
	if (!item)
		return;

	item->time_before = ktime_get();
	pr_info("Hello, world!\n");
	item->time_after = ktime_get();

	list_add_tail(&item->list, &event_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *item, *tmp;
	s64 duration_ns;

	list_for_each_entry_safe(item, tmp, &event_list, list) {
		duration_ns = ktime_to_ns(ktime_sub(item->time_after,
						    item->time_before));
		pr_info("hello1: print duration = %lld ns\n", duration_ns);
		list_del(&item->list);
		kfree(item);
	}

	pr_info("hello1: module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
