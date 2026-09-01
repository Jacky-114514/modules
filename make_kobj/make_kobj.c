#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/init.h>   
#include <linux/slab.h>   
#include <linux/kobject.h>

struct kobject *my_kobj_01;
struct kobject *my_kobj_02;
struct kobject *my_kobj_03;
struct kobj_type myktype;

static int __init mkboj_init(void)
{
    int ret;

    my_kobj_01 = kobject_create_and_add("my_kobj_1", NULL);

    my_kobj_02 = kobject_create_and_add("my_kobj_2", my_kobj_01);

    my_kobj_03 = kzalloc(sizeof(struct kobject), GFP_KERNEL);
    ret = kobject_init_and_add(my_kobj_03, &myktype, NULL, "%s", "my_kobj_3");

    return 0;   
}

static void __exit mkboj_exit(void)
{
    kobject_put(my_kobj_01);
    kobject_put(my_kobj_02);
    kobject_put(my_kobj_03);
}

module_init(mkboj_init);
module_exit(mkboj_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple mkobj kernel module");
