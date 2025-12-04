#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/bug.h> 
#include "hello1.h"

MODULE_AUTHOR("IO-32 Student Lopushenko Kyrylo");
MODULE_DESCRIPTION("Hello world module 2: Buggy Caller");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int print_count = 1;
module_param(print_count, uint, S_IRUGO);
MODULE_PARM_DESC(print_count, "Number of times to print");

static int __init hello2_init(void)
{
	unsigned int i;

	pr_info("hello2: Module loaded with print_count = %u\n", print_count);

	
	BUG_ON(print_count > 10);

	if (print_count == 0 || (print_count >= 5 && print_count <= 10)) {
		pr_warn("hello2: Warning: print_count is %u\n", print_count);
	}

	for (i = 0; i < print_count; i++) {
		print_hello();
	}

	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: Module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
