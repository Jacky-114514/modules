#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/sysfs.h>

extern struct bus_type my_bus;

void my_device_release(struct device *dev) {
    printk("%s\n", __func__);
}


struct device my_device = {
    .init_name = "my_device",
    .bus = &my_bus,
    .release = my_device_release,
    .devt = ((255 << 20 | 0)),
};

static int device_init(void) {
    int ret;

    ret = device_register(&my_device);

    return 0;
}

static void device_exit(void) {
    device_unregister(&my_device);
}

module_init(device_init);
module_exit(device_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("jacky");
MODULE_VERSION("V1.0");