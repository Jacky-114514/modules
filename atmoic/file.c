#include <linux/module.h>   // 所有模块必须包含
#include <linux/kernel.h>   // 用于 printk
#include <linux/init.h>     // 用于 __init 和 __exit 宏
#include <linux/stat.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>

#include <linux/cdev.h>
#include <linux/device.h>
 

#include <linux/uaccess.h>
#include <asm/atomic.h>

struct test_device {
    dev_t dev_num;
    struct cdev cdev;
    struct class *class;
    struct device *device;
    char kbuf[32];
};

static atomic64_t lock = ATOMIC_INIT(1); 

static struct test_device test_device = {
    .kbuf = "Assume this is a register data" 
};

static int fops_open (struct inode * inode, struct file * filp) {
    if (!atomic64_dec_and_test(&lock)) {
        atomic64_inc(&lock);
        return -EBUSY;
    }

    filp -> private_data = &test_device;
    printk("open success\n");
    return 0;
}

static ssize_t fops_read (struct file * filp, char __user *buf, size_t size, loff_t *ops) {
    struct test_device *test_device = (struct test_device *)filp -> private_data;

    if (copy_to_user(buf, test_device->kbuf, strlen(test_device->kbuf)) != 0) {
        printk("copy_to_user error\n");
        return -1;
    }

    printk("read success\n");

    return 0;
}

static ssize_t fops_write (struct file *filp, const char __user *buf, size_t size, loff_t *ops) {
    struct test_device *test_device = (struct test_device *)filp -> private_data;

    printk("starting fops_write\n");
    memset(test_device->kbuf, 0, sizeof(test_device->kbuf));

    if (copy_from_user(test_device->kbuf, buf, size) != 0) {
        printk("copy_from_user error!\n");
    }
    
    printk("kbuf is: %s\n", test_device->kbuf);
    return 0;
}

static int fops_release (struct inode *inode, struct file *filp) {
    atomic64_inc(&lock);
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


    ret = alloc_chrdev_region(&test_device.dev_num, 0, 1, "chardev_alloc");
    if (ret < 0) {
        goto err_chrdev;
    }

    printk("major:%d, minor:%d", MAJOR(test_device.dev_num), MINOR(test_device.dev_num));
    printk("alloc_chrdev_region is ok\n");

    test_device.cdev.owner = THIS_MODULE;
    cdev_init(&test_device.cdev, &fops);
    ret = cdev_add(&test_device.cdev, test_device.dev_num, 1);
    if (ret < 0) {
        goto err_cdev_add;
    }

    test_device.class = class_create(THIS_MODULE, "test_calss");
    if(IS_ERR(test_device.class)) {
        ret = PTR_ERR(test_device.class);
        goto err_class_create;
    }
    test_device.device = device_create(test_device.class, NULL, test_device.dev_num, NULL, "test_device");
    if(IS_ERR(test_device.device)) {
        ret = PTR_ERR(test_device.device);
        goto err_device_create;
    }

    return 0;   
    
err_device_create:
    device_destroy(test_device.class, test_device.dev_num);
err_class_create:
    class_destroy(test_device.class);
err_cdev_add:
    unregister_chrdev_region(test_device.dev_num, 1);
    return ret;
err_chrdev:
    return ret;
}

static void __exit chardev_exit(void)
{
    cdev_del(&test_device.cdev);
    unregister_chrdev_region(test_device.dev_num, 1);

    device_destroy(test_device.class, test_device.dev_num);
    class_destroy(test_device.class);
    
    printk("Goodbye!\n");
}

module_init(chardev_init);
module_exit(chardev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
