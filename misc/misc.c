#include <linux/module.h>   // 所有模块必须包含
#include <linux/kernel.h>   // 用于 printk
#include <linux/init.h>     // 用于 __init 和 __exit 宏
#include <linux/stat.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>

#include <linux/cdev.h>
#include <linux/device.h>

#include <linux/uaccess.h>
#include <linux/miscdevice.h>

static int fops_open (struct inode * inode, struct file * filp) {
    printk("opening\n");
    return 0;
}

static ssize_t fops_read (struct file * filp, char __user *buf, size_t size, loff_t *ops) {
    printk("read success\n");

    return 0;
}

static ssize_t fops_write (struct file *filp, const char __user *buf, size_t size, loff_t *ops) {

    return 0;
}

static int fops_release (struct inode *inode, struct file *filp) {

    return 0;
}

struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = fops_open,
    .read = fops_read,
    .write = fops_write,
    .release = fops_release,
};

struct miscdevice mdev = {
    .fops = &fops,
    .name = "misc_device",
    .minor = MISC_DYNAMIC_MINOR,
};

static int __init chardev_init(void)
{

    int ret;

    ret = misc_register(&mdev);


    return 0;   
}

static void __exit chardev_exit(void)
{
    misc_deregister(&mdev);
    
    printk("Goodbye!\n");
}

module_init(chardev_init);
module_exit(chardev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
