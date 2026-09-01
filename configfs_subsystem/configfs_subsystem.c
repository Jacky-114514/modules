#include <linux/module.h> 
#include <linux/kernel.h> 
#include <linux/init.h>   
#include <linux/slab.h>
#include <linux/configfs.h>

static const struct config_item_type configfs_item_type = {
    .ct_owner = THIS_MODULE,
    .ct_item_ops = NULL,
    .ct_group_ops = NULL,
    .ct_attrs = NULL,
    .ct_bin_attrs = NULL,
};

static struct configfs_subsystem configfs_subsys = {
    .su_group = {
        .cg_item = {
            .ci_namebuf = "my_configfs_system",
            .ci_type = &configfs_item_type,
        }
    }
};

static int __init configfs_subsystem_init(void)
{
    config_group_init(&configfs_subsys.su_group);

    configfs_register_subsystem(&configfs_subsys);


    return 0;   
}

static void __exit configfs_subsystem_exit(void)
{
    configfs_unregister_subsystem(&configfs_subsys);
}

module_init(configfs_subsystem_init);
module_exit(configfs_subsystem_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple ConfigFS subsystem kernel module");
