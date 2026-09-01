#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/kobject.h>

static struct kobject *my_kobj_01;

ssize_t value_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf) {
    ssize_t count;
    count = sprintf(buf, "show_myvalue1\n");
    return count;
}


ssize_t value_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t count) {
    printk("buf is %s\n", buf);
    return count;
}


struct kobj_attribute value1 = __ATTR(value1, 0664, value_show, value_store);
struct kobj_attribute value2 = __ATTR(value2, 0664, value_show, value_store);

static struct attribute *myattrs[] = {
    &value1.attr,
    &value2.attr,
    NULL,
};

static const struct attribute_group my_attr_group = {
    .name = "my_attribute_group",
    .attrs = myattrs,
};


static int __init mkboj_init(void)
{
    int ret;

    my_kobj_01 = kobject_create_and_add("my_kobj_01", NULL);
    ret = sysfs_create_group(my_kobj_01, &my_attr_group);
    
    return 0;
}

static void __exit mkboj_exit(void)
{
    kobject_put(my_kobj_01);
}

module_init(mkboj_init);
module_exit(mkboj_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple mkobj kernel module");
