#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/init.h>    
#include <linux/platform_device.h>

static struct resource test_resource[] = {
    [0] = {
        .start  = 0X27320004,
        .end    = 0X27320008, 

        .flags   = IORESOURCE_MEM,
    },
    [1] = {
        .start  = 0x2732000C,
        .end    = 0x27320010, 
        .flags   = IORESOURCE_MEM,
    },
    [2] = {
        .start  = 17,
        .end    = 17,
        .flags  = IORESOURCE_IRQ,
    },
};

void platform_device_release(struct device *dev) {
    printk(KERN_INFO "platform device release\n");
}

struct platform_device platform_test_device = {
    .name = "plaform_test_device",
    .id = -1,
    .resource = test_resource,
    .num_resources = ARRAY_SIZE(test_resource),
    .dev = {
        .release = platform_device_release,
    },
};



static int __init plaform_device_init(void)
{
    platform_device_register(&platform_test_device);
    printk(KERN_INFO "plaform_device register\n");
    return 0;   
}

static void __exit platform_device_exit(void)
{   
    platform_device_unregister(&platform_test_device);
    printk(KERN_INFO "plaform_device unregister\n");
}

module_init(plaform_device_init);
module_exit(platform_device_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");