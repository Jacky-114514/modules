#include <linux/module.h> 
#include <linux/kernel.h> 
#include <linux/init.h>   
#include <linux/slab.h>
#include <linux/configfs.h>

static struct config_group test_group;

struct myitem {
    struct config_item item;
    int size;
    void *attr;
    // Add any additional fields for your item here
};

struct mygroup {
    struct config_group group;
};

struct config_group *mymake_group(struct config_group *group, const char *name);

void my_item_release(struct config_item *item) {
    struct myitem *my_item = container_of(item, struct myitem, item);

    kfree(my_item);

    printk("%s\n", __func__);
}

static struct configfs_item_operations my_item_ops = {
    .release = my_item_release,
};

ssize_t myreadonly_show(struct config_item *item, char *page) {
    printk("%s\n", __func__);

    struct myitem *my_item = container_of(item, struct myitem, item);

    memcpy(page, my_item->attr, my_item->size);

    return my_item->size;
}

ssize_t mywriteonly_store(struct config_item *item, const char *page, size_t size) {
    // Implementation for write-only attribute
    printk("%s\n", __func__);

    struct myitem *my_item = container_of(item, struct myitem, item);

    my_item->attr = kmemdup(page, size, GFP_KERNEL);
    my_item->size = size;

    return my_item->size;
}

CONFIGFS_ATTR_RO(my, readonly);
CONFIGFS_ATTR_WO(my, writeonly);

struct configfs_attribute *my_ct_attrs[] = {
    &myattr_readonly,
    &myattr_writeonly,
    NULL
};

static const struct config_item_type mygroup_item_type = {
    .ct_owner = THIS_MODULE,
    .ct_item_ops = &my_item_ops, // Define your item operations if needed
    .ct_attrs = my_ct_attrs, // Define your attributes here
};

struct config_item *test_make_item(struct config_group *group, const char *name) {
    struct myitem *new_item;

    printk("%s\n", __func__);

    new_item = kzalloc(sizeof(*new_item), GFP_KERNEL);
    if (!new_item)
        return ERR_PTR(-ENOMEM);

    config_item_init_type_name(&new_item->item, name, &mygroup_item_type);

    return &new_item->item;
}

void my_group_delete_item(struct config_group *group, struct config_item *item) {
    config_item_put(item);
    printk("%s\n", __func__);
}

// static const struct config_item_type mygroup_type = {
//     .ct_owner = THIS_MODULE,
// };

struct configfs_group_operations test_group_ops = {
    .make_item = test_make_item,
    .drop_item = my_group_delete_item,
    .make_group = mymake_group,
};

static const struct config_item_type test_configfs_item_type = {
    .ct_owner = THIS_MODULE,
    .ct_group_ops = &test_group_ops,
};

struct config_group *mymake_group(struct config_group *group, const char *name) {
    struct mygroup *new_group;

    printk("%s\n", __func__);

    new_group = kzalloc(sizeof(*new_group), GFP_KERNEL);
    if (!new_group)
        return ERR_PTR(-ENOMEM);

    config_group_init_type_name(&new_group->group, name, &test_configfs_item_type);

    return &new_group->group;
}



static const struct config_item_type configfs_item_type = {
    .ct_owner = THIS_MODULE,
    .ct_group_ops = NULL,
};

static struct configfs_subsystem configfs_subsys = {
    .su_group = {
        .cg_item = {
            .ci_namebuf = "my_configfs_system",
            .ci_type = &configfs_item_type,
        }
    }
};

static int __init configfs_group_init(void)
{
    config_group_init(&configfs_subsys.su_group);

    configfs_register_subsystem(&configfs_subsys);

    config_group_init_type_name(&test_group, "test_group", &test_configfs_item_type);
    configfs_register_group(&configfs_subsys.su_group, &test_group);


    return 0;   
}

static void __exit configfs_group_exit(void)
{
    configfs_unregister_subsystem(&configfs_subsys);
}

module_init(configfs_group_init);
module_exit(configfs_group_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple ConfigFS group kernel module");
