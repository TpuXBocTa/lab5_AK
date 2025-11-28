#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>

#include "hello1.h"

MODULE_INFO(depends, "hello1");
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Panov");
MODULE_DESCRIPTION("hello2 frontend");
MODULE_VERSION("1.0");

static unsigned int counter = 1;
module_param(counter, uint, 0644);
MODULE_PARM_DESC(counter, "counter");

static int __init hello2_init(void)
{
	int ret = print_hello(counter);
	if (ret)
		pr_err("[hello2] ret=%d\n", ret);
	return ret;
}

static void __exit hello2_exit(void)
{
	pr_info("[hello2] exit\n");
}

module_init(hello2_init);
module_exit(hello2_exit);

