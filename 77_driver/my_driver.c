#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/sysfs.h>

extern struct bus_type my_bus;

int my_driver_probe(struct device *dev) {
    printk("%s\n", __func__);
    return 0;
}

int my_driver_remove(struct device *dev) {
    printk("%s\n", __func__);
    return 0;
}

struct device_driver my_driver = {
    .name = "my_device",
    .bus = &my_bus,
    .probe = my_driver_probe,
    .remove = my_driver_remove,
};

static int my_driver_init(void) {
    int ret;

    ret = driver_register(&my_driver);

    return 0;
}

static void my_driver_exit(void) {
    driver_unregister(&my_driver);
}

module_init(my_driver_init);
module_exit(my_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("jacky");
MODULE_VERSION("V1.0");