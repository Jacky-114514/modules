#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/kobject.h>

struct myobj {
    struct kobject kobj;
    int value1;
    int value2;
};

static struct myobj *my_kobj_01;

static void myktype_release(struct kobject *kobject)
{
    struct myobj *mykobj = container_of(kobject, struct myobj, kobj);

    pr_info("%s\n", __func__);
    kfree(mykobj);
}

static ssize_t my_show(struct kobject *kobject, struct attribute *attr,
                       char *buf)
{
    struct myobj *my_kobj = container_of(kobject, struct myobj, kobj);

    if (strcmp(attr->name, "value1") == 0)
        return sysfs_emit(buf, "%d\n", my_kobj->value1);

    if (strcmp(attr->name, "value2") == 0)
        return sysfs_emit(buf, "%d\n", my_kobj->value2);

    return -EINVAL;
}

static ssize_t my_store(struct kobject *kobject, struct attribute *attr,
                        const char *buf, size_t size)
{
    struct myobj *my_kobj = container_of(kobject, struct myobj, kobj);
    int value;
    int ret;

    ret = kstrtoint(buf, 10, &value);
    if (ret)
        return ret;

    if (strcmp(attr->name, "value1") == 0)
        my_kobj->value1 = value;
    else if (strcmp(attr->name, "value2") == 0)
        my_kobj->value2 = value;
    else
        return -EINVAL;

    return size;
}

static const struct sysfs_ops sysfs_ops = {
    .show = my_show,
    .store = my_store,
};

static struct attribute value1 = {
    .name = "value1",
    .mode = 0664,
};

static struct attribute value2 = {
    .name = "value2",
    .mode = 0664,
};

static struct attribute *myattrs[] = {
    &value1,
    &value2,
    NULL,
};

static const struct attribute_group default_group = {
    .name = "my_attribute_group",
    .attrs = myattrs,
};

static const struct attribute_group *my_default_groups[] = {
    &default_group,
    NULL,
};

static const struct kobj_type myktype = {
    .release = myktype_release,
    .default_groups = my_default_groups,
    .sysfs_ops = &sysfs_ops,
};

static int __init mkboj_init(void)
{
    int ret;

    my_kobj_01 = kzalloc(sizeof(*my_kobj_01), GFP_KERNEL);
    if (!my_kobj_01)
        return -ENOMEM;

    my_kobj_01->value1 = 1;
    my_kobj_01->value2 = 1;

    ret = kobject_init_and_add(&my_kobj_01->kobj, &myktype, NULL,
                               "%s", "my_kobj_01");
    if (ret) {
        kobject_put(&my_kobj_01->kobj);
        my_kobj_01 = NULL;
        return ret;
    }

    return 0;
}

static void __exit mkboj_exit(void)
{
    kobject_put(&my_kobj_01->kobj);
}

module_init(mkboj_init);
module_exit(mkboj_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple mkobj kernel module");
