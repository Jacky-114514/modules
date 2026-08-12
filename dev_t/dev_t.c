#include <linux/module.h>   // 所有模块必须包含
#include <linux/kernel.h>   // 用于 printk
#include <linux/init.h>     // 用于 __init 和 __exit 宏
#include <linux/stat.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>


static int major = 0;
static int minor = 0;

static dev_t dev_num;

module_param(major, int, S_IRUGO);
module_param(minor, int, S_IRUGO);


static int __init chardev_init(void)
{

    int ret;

    if (major) {
        printk("major is %d\n", major);
        printk("minor is %d\n", minor);

        dev_num = MKDEV(major, minor);

        ret = register_chrdev_region(dev_num, 1, "chrdev");

        if (ret < 0) {
            printk("register char_dev failed!\n");
        }

        printk("register_chrdev_region is ok\n");
    } else {
        ret = alloc_chrdev_region(&dev_num, 0, 1, "chardev_alloc");

        if (ret < 0) {
            printk("alloc register char_dev failed!\n");
        }

        printk("major:%d, minor:%d", MAJOR(dev_num), MINOR(dev_num));
        printk("alloc_chrdev_region is ok\n");
    }   


    return 0;   
}

static void __exit chardev_exit(void)
{
    unregister_chrdev_region(dev_num, 1);
    printk("Goodbye!\n");
}

module_init(chardev_init);
module_exit(chardev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
