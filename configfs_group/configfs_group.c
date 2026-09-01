#include <linux/module.h> 
#include <linux/kernel.h> 
#include <linux/init.h>   
#include <linux/slab.h>
#include <linux/configfs.h>

static struct config_group test_group;

static const struct config_item_type test_configfs_item_type = {
    .ct_owner = THIS_MODULE,
    .ct_item_ops = NULL,
    .ct_group_ops = NULL,
    .ct_attrs = NULL,
    .ct_bin_attrs = NULL,
};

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
