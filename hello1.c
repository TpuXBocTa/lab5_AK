#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/errno.h>

#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Panov");
MODULE_DESCRIPTION("hello1 backend");
MODULE_VERSION("1.0");

static LIST_HEAD(hello_list);

int print_hello(unsigned int counter)
{
	unsigned int i;

	if (counter == 0 || (counter >= 5 && counter <= 10))
		pr_warn("[hello1] WARN counter=%u\n", counter);

	if (counter > 10)
		return -EINVAL;

	for (i = 1; i <= counter; i++) {
		struct hello_event *ev = kmalloc(sizeof(*ev), GFP_KERNEL);
		if (!ev)
			return -ENOMEM;

		ev->ts = ktime_get();
		list_add_tail(&ev->list, &hello_list);
		pr_info("[hello1] (%u/%u) Hello, world!\n", i, counter);
	}

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("[hello1] loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *pos, *n;
	unsigned int idx = 0;

	list_for_each_entry_safe(pos, n, &hello_list, list) {
		idx++;
		pr_info("[hello1] #%u t=%lld\n", idx,
			(long long)ktime_to_ns(pos->ts));
		list_del(&pos->list);
		kfree(pos);
	}

	pr_info("[hello1] unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);

