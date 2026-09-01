#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/sysfs.h>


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

ssize_t my_bus_show(struct bus_type *bus, char *buf) {
    return sprintf(buf, "%s\n", __func__);
}

struct bus_attribute mybus_attr = {
    .attr = {
        .name = "value",
        .mode = 0664,

    },
    .show = my_bus_show,
};
EXPORT_SYMBOL_GPL(my_bus);

static int bus_init(void) {
    int ret;

    ret = bus_register(&my_bus);
    ret = bus_create_file(&my_bus, &mybus_attr);

    return 0;
}

static void bus_exit(void) {
    bus_remove_file(&my_bus, &mybus_attr);
    bus_unregister(&my_bus);
}

module_init(bus_init);
module_exit(bus_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("jacky");
MODULE_VERSION("V1.0");