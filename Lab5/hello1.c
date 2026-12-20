// SPDX-License-Identifier: Dual BSD/GPL
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/errno.h>
#include <linux/init.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/types.h>

#include "hello1.h"

MODULE_AUTHOR("Oleksandr Chernenko");
MODULE_DESCRIPTION("Hello, world kernel module - part 1 (Lab 5)");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_entry {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(hello_list);

int print_hello(void)
{
	struct hello_entry *entry;

	entry = kmalloc(sizeof(*entry), GFP_KERNEL);
	if (!entry)
		return -ENOMEM;

	entry->time_before = ktime_get();
	pr_info("Hello, world!\n");
	entry->time_after = ktime_get();

	list_add_tail(&entry->list, &hello_list);

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("Module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_entry *entry, *tmp;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		s64 duration = ktime_to_ns(ktime_sub(entry->time_after,
						     entry->time_before));

		pr_info("Print duration: %lld ns\n", duration);
		list_del(&entry->list);
		kfree(entry);
	}

	pr_info("Module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
