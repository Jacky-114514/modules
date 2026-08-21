#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/init.h>    
#include <linux/platform_device.h>
#include <linux/mod_devicetable.h>

#include <linux/stat.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>

#include <linux/cdev.h>
#include <linux/device.h>

#include <linux/uaccess.h>
#include <linux/io.h>

#include <linux/of.h>

struct test_device {
    dev_t dev_num;
    struct cdev cdev;
    struct class *class;
    struct device *device;
    char kbuf[32];
    unsigned int *vir_gpio_dr;
    unsigned int *vir_gpio_ddr;
};

struct test_device test_device;

static int fops_open (struct inode * inode, struct file * filp) {
    filp -> private_data = &test_device;

    u32 reg_val;

    // 读取当前DDR配置
    reg_val = ioread32(test_device.vir_gpio_ddr);
    reg_val |= 0x00020002;  // 设置bit1和bit17为输出
    iowrite32(reg_val, test_device.vir_gpio_ddr);

    printk("opening\n");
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
    u32 reg_val;
    
    printk("starting fops_write\n");
    memset(test_device->kbuf, 0, sizeof(test_device->kbuf));

    if (copy_from_user(test_device->kbuf, buf, size) != 0) {
        printk("copy_from_user error!\n");
    }

    reg_val = ioread32(test_device->vir_gpio_dr);
    if (test_device->kbuf[0] == 1) {
        reg_val |= 0x00020002;
        printk(KERN_INFO "Set GPIO bit1 and bit17\n");
    } else if (test_device->kbuf[0] == 0) {
        reg_val &= ~(0x00020002);
        printk(KERN_INFO "Clear GPIO bit1 and bit17\n");
    }
    iowrite32(reg_val, test_device->vir_gpio_dr);
    
    printk("kbuf is: %s\n", test_device->kbuf);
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

int test_probe(struct platform_device * device) {

    int ret;
    int reg_0;
    int reg_1;
    struct resource *temp_resource_dr;
    // struct resource *temp_resource_ddr;

    printk("test_led match success, test_probe entered!\n");

    struct device_node *test_led_node = of_find_node_by_path("/topeet/led");
    printk("of_find_node_by_path name is : %s\n", test_led_node->name);

    struct property *test_led_compatible = of_find_property(test_led_node, "compatible", NULL);
    if (!test_led_compatible) {
        printk("Failed to find 'compatible' property\n");
        return -ENODEV;
    }
    printk("of_find_property compatible is : %s\n", (char *)test_led_compatible->value);

    int num = of_property_count_elems_of_size(test_led_node, "reg", sizeof(u32));
    if (num < 0) {
        printk("Failed to count 'reg' property elements\n");
        return -ENODEV;
    }
    printk("of_property_count_elems_of_size reg is : %d\n", num);

    ret = of_property_read_u32_index(test_led_node, "reg", 0, &reg_0);
    if (ret < 0) {
        printk("Failed to read 'reg' property\n");
        return -ENODEV;
    }
    printk("of_property_read_u32_index reg_0 is : %x\n", reg_0);

    ret = of_property_read_u32_index(test_led_node, "reg", 1, &reg_1);
    if (ret < 0) {
        printk("Failed to read 'reg' property\n");
        return -ENODEV;
    }
    printk("of_property_read_u32_index reg_1 is : %x\n", reg_1);

    temp_resource_dr = platform_get_resource(device, IORESOURCE_MEM, 0);
    if (!temp_resource_dr) {
        printk("Failed to get resource for GPIO_DR\n");
        return -ENODEV;
    }

    

//     ret = alloc_chrdev_region(&test_device.dev_num, 0, 1, "chardev_alloc");
//     if (ret < 0) {
//         goto err_chrdev;
//     }

//     printk("major:%d, minor:%d", MAJOR(test_device.dev_num), MINOR(test_device.dev_num));
//     printk("alloc_chrdev_region is ok\n");

//     test_device.cdev.owner = THIS_MODULE;
//     cdev_init(&test_device.cdev, &fops);
//     ret = cdev_add(&test_device.cdev, test_device.dev_num, 1);
//     if (ret < 0) {
//         goto err_cdev_add;
//     }

//     test_device.class = class_create(THIS_MODULE, "test_calss");
//     if(IS_ERR(test_device.class)) {
//         ret = PTR_ERR(test_device.class);
//         goto err_class_create;
//     }
//     test_device.device = device_create(test_device.class, NULL, test_device.dev_num, NULL, "test_device");
//     if(IS_ERR(test_device.device)) {
//         ret = PTR_ERR(test_device.device);
//         goto err_device_create;
//     }

//     test_device.vir_gpio_dr = ioremap(temp_resource_dr->start, 4);
//     if(IS_ERR(test_device.vir_gpio_dr)) {
//         ret = PTR_ERR(test_device.vir_gpio_dr);
//         goto err_vir_gpio_dr_create;
//     }
//     test_device.vir_gpio_ddr = ioremap(temp_resource_ddr->start, 4);
//     if(IS_ERR(test_device.vir_gpio_ddr)) {
//         ret = PTR_ERR(test_device.vir_gpio_ddr);
//         goto err_vir_gpio_ddr_create;
//     }

    return 0;   
    
// err_vir_gpio_ddr_create:
//     iounmap(test_device.vir_gpio_ddr);
// err_vir_gpio_dr_create:
//     iounmap(test_device.vir_gpio_dr);
// err_device_create:
//     device_destroy(test_device.class, test_device.dev_num);
// err_class_create:
//     class_destroy(test_device.class);
// err_cdev_add:
//     unregister_chrdev_region(test_device.dev_num, 1);
//     return ret;
// err_chrdev:
//     return ret;
}

int test_remove(struct platform_device *device) {

    printk(KERN_INFO "come into test_remove\n");

    return 0;
}

const struct platform_device_id test_id_table = {
    .name = "plaform_test_device",
};

const struct of_device_id of_match_table_id[] = {
    {.compatible = "test_led"},
    {}
};

struct platform_driver platform_test_driver = {
    .probe = test_probe,
    .remove = test_remove,
    .driver = {
        .name = "plaform_test_device",
        .owner = THIS_MODULE,
        .of_match_table = of_match_table_id,
    },
    .id_table = &test_id_table,
};

static int __init plaform_driver_init(void)
{
    platform_driver_register(&platform_test_driver);
    printk(KERN_INFO "plaform_driver register\n");
    return 0;   
}

static void __exit platform_driver_exit(void)
{   
    // cdev_del(&test_device.cdev);
    // unregister_chrdev_region(test_device.dev_num, 1);

    // device_destroy(test_device.class, test_device.dev_num);
    // class_destroy(test_device.class);

    // iounmap(test_device.vir_gpio_ddr);
    // iounmap(test_device.vir_gpio_dr);
    platform_driver_unregister(&platform_test_driver);
    printk(KERN_INFO "plaform_device unregister\n");
}

module_init(plaform_driver_init);
module_exit(platform_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
