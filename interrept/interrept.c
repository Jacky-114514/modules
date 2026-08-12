#include <linux/module.h>   
#include <linux/kernel.h>   
#include <linux/init.h>    
#include <linux/interrupt.h>
#include <linux/gpio.h>

int irq;
#define GPIO0_C1_PIN 17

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

static int __init interrupt_init(void)
{
    int ret;

    irq = gpio_to_irq(GPIO0_C1_PIN);
    printk(KERN_INFO "irq is %d\n", irq);

    ret = request_irq(irq, gpio_interrupt, IRQF_TRIGGER_RISING, "gpio0_c1_interrupt", NULL);
    if (ret < 0) {
        printk(KERN_INFO "request_irq is error");
        return -1;
    }

    tasklet_init(&_gpio_tasklet, gpio_tasklet, 1);

    return 0;  
}

static void __exit interrupt_exit(void)
{
    free_irq(irq, NULL);
    tasklet_enable(&_gpio_tasklet);
    tasklet_kill(&_gpio_tasklet);
    printk(KERN_INFO "Goodbye, world! (module unloaded)\n");
}

module_init(interrupt_init);
module_exit(interrupt_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
