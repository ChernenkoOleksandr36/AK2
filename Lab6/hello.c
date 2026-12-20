// SPDX-License-Identifier: Dual BSD/GPL
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/bug.h>
#include <linux/init.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/types.h>

MODULE_AUTHOR("Oleksandr Chernenko");
MODULE_DESCRIPTION("Hello, world kernel module with debugging (Lab 6)");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int repeat = 1;
module_param(repeat, uint, 0444);
MODULE_PARM_DESC(repeat,
		 "Number of times to print 'Hello, world!' (default: 1)");

struct hello_entry {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(hello_list);

static noinline void add_hello_entry(struct hello_entry *entry, ktime_t time)
{
	entry->time = time;
	list_add_tail(&entry->list, &hello_list);
}

static int __init hello_init(void)
{
	unsigned int i;

	BUG_ON(repeat > 10);

	if (repeat == 0 || (repeat >= 5 && repeat <= 10))
		pr_warn("Warning: unusual repeat value %u\n", repeat);

	for (i = 0; i < repeat; i++) {
		struct hello_entry *entry;

		if (i == 4)
			entry = NULL;
		else
			entry = kmalloc(sizeof(*entry), GFP_KERNEL);

		pr_info("Hello, world!\n");
		add_hello_entry(entry, ktime_get());
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_entry *entry, *tmp;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		pr_info("Event time: %lld ns\n", ktime_to_ns(entry->time));
		list_del(&entry->list);
		kfree(entry);
	}
}

module_init(hello_init);
module_exit(hello_exit);
