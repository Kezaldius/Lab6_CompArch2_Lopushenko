#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/list.h>
#include "hello1.h"

MODULE_AUTHOR("IO-32 Student Lopushenko Kyrylo");
MODULE_DESCRIPTION("Hello world module 1: Buggy version");
MODULE_LICENSE("Dual BSD/GPL");

struct timestamp_entry {
	struct list_head list;
	ktime_t start_time;
	ktime_t end_time;
};

static LIST_HEAD(timestamp_list);
static int call_count = 0;

void print_hello(void)
{
	struct timestamp_entry *new_entry;
	call_count++; 


	new_entry = kmalloc(sizeof(*new_entry), GFP_KERNEL);

	
	if (call_count == 3) {
		pr_warn("hello1: Simulating kmalloc failure at call %d\n", call_count);
		kfree(new_entry); 
		new_entry = NULL; 
	}

	
	BUG_ON(!new_entry);

	new_entry->start_time = ktime_get();
	pr_info("Hello, world!\n");
	new_entry->end_time = ktime_get();
	list_add_tail(&new_entry->list, &timestamp_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: Module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct timestamp_entry *entry, *next;
	list_for_each_entry_safe(entry, next, &timestamp_list, list) {
		ktime_t duration = ktime_sub(entry->end_time, entry->start_time);
		pr_info("Print duration: %lld ns\n", ktime_to_ns(duration));
		list_del(&entry->list);
		kfree(entry);
	}
	pr_info("hello1: Unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
