// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/types.h>

MODULE_AUTHOR("Oleksandr Chernenko");
MODULE_DESCRIPTION("Hello, world kernel module (Lab 4)");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int repeat = 1;
module_param(repeat, uint, 0444);
MODULE_PARM_DESC(repeat,
		 "Number of times to print \"Hello, world!\" (default: 1)");

struct hello_entry {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(hello_list);

static void cleanup_hello_list(bool print_timestamps)
{
	struct hello_entry *entry, *tmp;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		if (print_timestamps)
			pr_info("Hello event time: %lld ns\n",
				ktime_to_ns(entry->timestamp));
		list_del(&entry->list);
		kfree(entry);
	}
}

static int __init hello_init(void)
{
	unsigned int i;

	if (repeat > 10) {
		pr_err("Invalid repeat value %u: must not exceed 10\n", repeat);
		return -EINVAL;
	}

	if (repeat == 0 || (repeat >= 5 && repeat <= 10))
		pr_warn("Warning: unusual repeat value %u\n", repeat);

	for (i = 0; i < repeat; i++) {
		struct hello_entry *entry;

		entry = kmalloc(sizeof(*entry), GFP_KERNEL);
		if (!entry) {
			cleanup_hello_list(false);
			return -ENOMEM;
		}

		entry->timestamp = ktime_get();
		list_add_tail(&entry->list, &hello_list);
		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	cleanup_hello_list(true);
}

module_init(hello_init);
module_exit(hello_exit);
