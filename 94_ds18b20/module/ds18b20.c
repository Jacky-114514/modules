#include <linux/init.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/kdev_t.h>
#include <linux/slab.h>
#include <linux/gpio.h>
#include <linux/gpio/consumer.h>
#include <linux/delay.h>

struct ds18b20_data {
    dev_t dev_num;
    struct cdev ds18b20_cdev;
    struct class *ds18b20_class;
    struct device *ds18b20_device;
    struct gpio_desc *ds18b20_gpio;
};

struct ds18b20_data *ds18b20;

static int ds18b20_reset(void)
{
    int presence;

    /* 主机拉低总线至少 480us */
    gpiod_direction_output(ds18b20->ds18b20_gpio, 0);
    udelay(500);

    /* 释放总线 */
    gpiod_direction_input(ds18b20->ds18b20_gpio);

    /*
     * DS18B20 会在释放后的约 15~60us
     * 开始拉低总线。
     *
     * 我们在约 70us 时采样。
     */
    udelay(70);

    presence = gpiod_get_value(ds18b20->ds18b20_gpio);

    if (presence != 0) {
        pr_err("ds18b20: presence pulse not detected\n");
        return -ENODEV;
    }

    /*
     * 等待整个 reset/presence 周期结束
     */
    udelay(410);

    return 0;
}

void ds18b20_write_bit(int bit) {
    gpiod_direction_output(ds18b20->ds18b20_gpio, 1);

    udelay(3);

    gpiod_set_value(ds18b20->ds18b20_gpio, 0);

    udelay(3);

    if (bit) {
        gpiod_set_value(ds18b20->ds18b20_gpio, 1);
    }

    udelay(65);

    gpiod_set_value(ds18b20->ds18b20_gpio, 1);
}

void ds18b20_write_byte(int byte) {
    for (int i = 0; i < 8; i++) {
        ds18b20_write_bit((byte >> i) & 0x01);
    }
}

int ds18b20_read_bit(void) {
    gpiod_direction_output(ds18b20->ds18b20_gpio, 1);
    gpiod_set_value(ds18b20->ds18b20_gpio, 0);
    udelay(3);

    gpiod_direction_input(ds18b20->ds18b20_gpio);

    udelay(10);

    int bit = gpiod_get_value(ds18b20->ds18b20_gpio);

    udelay(60);

    return bit;
}

int ds18b20_read_byte(void) {
    int byte = 0;
    for (int i = 0; i < 8; i++) {
        byte |= ds18b20_read_bit() << i;
    }

    return byte;
}

static int read_temp(void)
{
    int ret;
    int temp_h;
    int temp_l;

    ret = ds18b20_reset();
    if (ret)
        return ret;

    ds18b20_write_byte(0xcc);
    ds18b20_write_byte(0x44);

    msleep(750);

    ret = ds18b20_reset();
    if (ret)
        return ret;

    ds18b20_write_byte(0xcc);
    ds18b20_write_byte(0xbe);

    temp_l = ds18b20_read_byte();
    temp_h = ds18b20_read_byte();

    int temp = (temp_h << 8) | temp_l;

    return temp;
}
const struct of_device_id ds18b20_match_table[] = {
    {.compatible = "ds18b20"},
    {}
};

int ds18b20_open (struct inode *inode, struct file *file) {
    printk("enter into ds18b20_open");
    return 0;
}

ssize_t ds18b20_read (struct file *file, char __user *buf, size_t size, loff_t *offs) {
    printk("enter into ds18b20_read");

    int temperature = read_temp();

    if (copy_to_user(buf, &temperature, sizeof(temperature))) {
        return -1;
    }

    return 0;
}

int ds18b20_release (struct inode *inode, struct file *file) {
    printk("enter into ds18b20_release");
    return 0;
}

long ds18b20_ioctl (struct file *, unsigned int, unsigned long) {
    
}

const struct file_operations ds18b20_fops = {
    .open = ds18b20_open,
    .read = ds18b20_read,
    .release = ds18b20_release,
    .unlocked_ioctl = ds18b20_ioctl,
    .owner = THIS_MODULE,
};

int ds18b20_probe(struct platform_device *pdev) {
    printk("enter into ds18b20_probe!\n");

    int ret;

    ds18b20 = kzalloc(sizeof(*ds18b20), GFP_KERNEL);
    if (ds18b20 == NULL) {
        ret = -ENOMEM;
        dev_err(&pdev->dev, "ds18b20 kzalloc failed!, ret = %d\n", ret);
        goto error_0;
    }

    ret = alloc_chrdev_region(&ds18b20->dev_num, 0, 1, "myds18b20");
    if (ret < 0) {
        ret = -EAGAIN;
        dev_err(&pdev->dev, "alloc_chrdev_region err, ret = %d\n", ret);
        goto error_1;
    }

    cdev_init(&ds18b20->ds18b20_cdev, &ds18b20_fops);

    ds18b20->ds18b20_cdev.owner = THIS_MODULE;
    cdev_add(&ds18b20->ds18b20_cdev, ds18b20->dev_num, 1);

    ds18b20->ds18b20_class = class_create(THIS_MODULE, "sensors");
    if (IS_ERR(ds18b20->ds18b20_class)) {
        ret = PTR_ERR(ds18b20->ds18b20_class);
        dev_err(&pdev->dev, "class_create error, ret = %d\n", ret);
        goto error_2;
    }

    ds18b20->ds18b20_device = device_create(ds18b20->ds18b20_class, NULL, ds18b20->dev_num, NULL, "ds18b20");
    if (IS_ERR(ds18b20->ds18b20_device)) {
        ret = PTR_ERR(ds18b20->ds18b20_device);
        dev_err(&pdev->dev, "device_create error, ret = %d\n", ret);
        goto error_3;
    }

    ds18b20->ds18b20_gpio = gpiod_get_optional(&pdev->dev, "ds18b20", 0);
    if (ds18b20->ds18b20_gpio == NULL) {
        ret = -EBUSY;
        goto error_4;
    }
    
    gpiod_direction_output(ds18b20->ds18b20_gpio, 1);

    int temp_raw = read_temp();   // 原始值
    int temp_int, temp_frac;
    int sign = 1;

    if (temp_raw < 0) {
        sign = -1;
        temp_raw = -temp_raw;
    }

    temp_int = temp_raw / 16;
    temp_frac = (temp_raw % 16) * 100 / 16;   // 两位小数
    printk("temperature is: %s%d.%02d C\n",
        sign < 0 ? "-" : "", temp_int, temp_frac);

    return 0;

error_4:
    device_destroy(ds18b20->ds18b20_class, ds18b20->dev_num);
error_3:
    class_destroy(ds18b20->ds18b20_class);
    unregister_chrdev_region(ds18b20->dev_num, 1);
error_2:
    cdev_del(&ds18b20->ds18b20_cdev);
error_1:
    kfree(ds18b20);
error_0:
    return ret;
}


struct platform_driver ds18b20_driver =  {
    .probe = ds18b20_probe,
    .driver = {
        .name = "ds18b20",  
        .owner = THIS_MODULE,
        .of_match_table = ds18b20_match_table,
    }
};

static int __init ds18b20_init(void) {
    int ret = 0;

    ret = platform_driver_register(&ds18b20_driver);
    if (ret < 0) {
        pr_err("ds18b02 platform driver register failed! %d\n", ret);
    }

    return 0;
}

static void __exit ds18b20_exit(void) {
    gpiod_put(ds18b20->ds18b20_gpio);
    device_destroy(ds18b20->ds18b20_class, ds18b20->dev_num);
    class_destroy(ds18b20->ds18b20_class);
    cdev_del(&ds18b20->ds18b20_cdev);
    unregister_chrdev_region(ds18b20->dev_num, 1);
    kfree(ds18b20);
    platform_driver_unregister(&ds18b20_driver);
    printk("module_exit done\n");
}

module_init(ds18b20_init);
module_exit(ds18b20_exit);
MODULE_LICENSE("GPL");