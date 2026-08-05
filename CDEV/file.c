#include <linux/module.h>   // 所有模块必须包含
#include <linux/kernel.h>   // 用于 printk
#include <linux/init.h>     // 用于 __init 和 __exit 宏
#include <linux/stat.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>

#include <linux/cdev.h>
#include <linux/device.h>

#include <linux/uaccess.h>

static dev_t dev_num;

struct cdev cdev;

struct class *class;
struct device *device;

static char kbuf[32] = "Assume this is a register data";

static int fops_open (struct inode * inode, struct file * filp) {
    printk("opening\n");
    return 0;
}

static ssize_t fops_read (struct file * filp, char __user *buf, size_t size, loff_t *ops) {
    

    if (copy_to_user(buf, kbuf, strlen(kbuf)) != 0) {
        printk("copy_to_user error\n");
        return -1;
    }

    printk("read success\n");

    return 0;
}

static ssize_t fops_write (struct file *filp, const char __user *buf, size_t size, loff_t *ops) {

    printk("starting fops_write\n");
    memset(kbuf, 0, sizeof(kbuf));

    if (copy_from_user(kbuf, buf, size) != 0) {
        printk("copy_from_user error!\n");
    }
    
    printk("kbuf is: %s\n", kbuf);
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


static int __init chardev_init(void)
{

    int ret;

    ret = alloc_chrdev_region(&dev_num, 0, 1, "chardev_alloc");

    if (ret < 0) {
        printk("alloc register char_dev failed!\n");
    }

    printk("major:%d, minor:%d", MAJOR(dev_num), MINOR(dev_num));
    printk("alloc_chrdev_region is ok\n");

    cdev.owner = THIS_MODULE;
    cdev_init(&cdev, &fops);

    cdev_add(&cdev, dev_num, 1);

    class = class_create(THIS_MODULE, "test_calss");
    device = device_create(class, NULL, dev_num, NULL, "test_device");

    return 0;   
}

static void __exit chardev_exit(void)
{
    cdev_del(&cdev);
    unregister_chrdev_region(dev_num, 1);

    device_destroy(class, dev_num);
    class_destroy(class);
    
    printk("Goodbye!\n");
}

module_init(chardev_init);
module_exit(chardev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
