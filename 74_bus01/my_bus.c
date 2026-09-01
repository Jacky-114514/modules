#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/device.h>

int mybus_match(struct device *dev, struct device_driver *drv) {
    
    return (strcmp(dev_name(dev), drv->name) == 0);
}

int mybus_probe(struct device *dev) {

    struct device_driver *drv = dev->driver;

    if (drv->probe) {
        drv->probe(dev);
    }

    return 0;
}

struct bus_type my_bus = {
    .name = "my_bus",
    .match = mybus_match,
    .probe = mybus_probe,
};


static int bus_init(void) {
    int ret;

    ret = bus_register(&my_bus);

    return 0;
}

static void bus_exit(void) {
    bus_unregister(&my_bus);
}

module_init(bus_init);
module_exit(bus_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("jacky");
MODULE_VERSION("V1.0");