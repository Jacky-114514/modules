#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/gpio.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>

struct ds18b20 {
    dev_t dev_num;
    struct cdev ds18b20_cdev;
    struct class *ds18b20_class;
    struct device *ds18b20_device;
    struct gpio_desc *ds18b20_gpio;
};

struct ds18b20 *ds18b20_date;


const struct file_operations ds18b20_fops = {
    .open = ,

}

int ds18b20_probe(struct platform_device *pdev) {
    ds18b20_date = kzalloc(sizeof(*ds18b20), GFP_KERNEL);

    ds18b20_date->dev_num = alloc_chrdev_region(&ds18b20_date->dev_num, 0, 1, "ds18b20");

    cdev_init(&ds18b20_date->ds18b20_cdev, &ds18b20_fops);
    cdev_add(&ds18b20_date->ds18b20_cdev, ds18b20_date->dev_num, 1);

    ds18b20_date->ds18b20_calss = class_create(THIS_MODULE, "sensor");

    device_create();
}



struct platform_driver ds18b20_driver {
    .probe = ds18b20_probe,


}

static int __init ds18b20_init(void) {
    int ret = platform_register_drivers(&ds18b20_driver);
}

static void __exit ds18b20_exit(void) {

}

module_init(ds18b20_init);
module_init(ds18b20_exit);
