#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/init.h>    
#include <linux/platform_device.h>
#include <linux/mod_devicetable.h>

#include <linux/interrupt.h>
#include <linux/gpio.h>

int irq;

void gpio_tasklet(unsigned long data) {
    printk(KERN_INFO "interrupt_tasklet happened, data is:%ld\n", data);
}
 
/*
DECLARE_TASKLET("gpio0_c1", gpio_tasklet, 1);
*/

struct tasklet_struct _gpio_tasklet;

irqreturn_t gpio_interrupt(int irq, void *args) {
    printk(KERN_INFO "interrupt happened\n");
    tasklet_schedule(&_gpio_tasklet);

    return IRQ_HANDLED;
}

int test_probe(struct platform_device * device) {

    int ret;
    
    struct resource *temp_resource_irq;

    printk(KERN_INFO "come into test_probe\n");
    temp_resource_irq = platform_get_resource(device, IORESOURCE_IRQ, 0);

    irq = gpio_to_irq(temp_resource_irq->start);
    printk(KERN_INFO "irq is %d\n", irq);

    ret = request_irq(irq, gpio_interrupt, IRQF_TRIGGER_RISING, "gpio0_c1_interrupt", NULL);
    if (ret < 0) {
        printk(KERN_INFO "request_irq is error");
        return -1;
    }

    tasklet_init(&_gpio_tasklet, gpio_tasklet, 1);

    return 0;
}

int test_remove(struct platform_device *device) {

    printk(KERN_INFO "come into test_remove\n");

    return 0;
}

const struct platform_device_id test_id_table = {
    .name = "plaform_test_device",
};

struct platform_driver platform_test_driver = {
    .probe = test_probe,
    .remove = test_remove,
    .driver = {
        .name = "plaform_test_device",
        .owner = THIS_MODULE,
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
    free_irq(irq, NULL);
    tasklet_enable(&_gpio_tasklet);
    tasklet_kill(&_gpio_tasklet);
    platform_driver_unregister(&platform_test_driver);
    printk(KERN_INFO "plaform_device unregister\n");
}

module_init(plaform_driver_init);
module_exit(platform_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
