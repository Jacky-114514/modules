#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/init.h>   
#include <linux/slab.h>   
#include <linux/kobject.h>

struct kobject *my_kobj_01;
struct kobject *my_kobj_02;
struct kobject *my_kobj_03;

void myktype_release(struct kobject *kobj) {
    printk("%s\n", __func__);
    kfree(kobj);
}

struct kobj_type myktype = {
    .release = myktype_release,
};

static int __init mkboj_init(void)
{
    int ret;

    my_kobj_01 = kobject_create_and_add("my_kobj_1", NULL);
    printk("my_kobj_01 kref is %d\n", my_kobj_01->kref.refcount.refs.counter);

    printk("=====================================\n");

    my_kobj_02 = kobject_create_and_add("my_kobj_2", my_kobj_01);
    printk("my_kobj_01 kref is %d\n", my_kobj_01->kref.refcount.refs.counter);
    printk("my_kobj_02 kref is %d\n", my_kobj_02->kref.refcount.refs.counter);

    my_kobj_03 = kzalloc(sizeof(struct kobject), GFP_KERNEL);
    ret = kobject_init_and_add(my_kobj_03, &myktype, NULL, "%s", "my_kobj_3");
    printk("my_kobj_03 kref is %d\n", my_kobj_03->kref.refcount.refs.counter);

    return 0;   
}

void printk_kref(void) {
    printk("=====================================\n");
    printk("my_kobj_01 kref is %d\n", my_kobj_01->kref.refcount.refs.counter);
    printk("my_kobj_02 kref is %d\n", my_kobj_02->kref.refcount.refs.counter);
    printk("my_kobj_03 kref is %d\n", my_kobj_03->kref.refcount.refs.counter);
    printk("=====================================\n");
    return;
}

static void __exit mkboj_exit(void)
{
    printk_kref();
    kobject_put(my_kobj_01);
    printk_kref();
    kobject_put(my_kobj_02);
    printk_kref();
    kobject_put(my_kobj_03);
    printk_kref();
}

module_init(mkboj_init);
module_exit(mkboj_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple mkobj kernel module");
