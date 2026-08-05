#include <linux/module.h>   // 所有模块必须包含
#include <linux/kernel.h>   // 用于 printk
#include <linux/init.h>     // 用于 __init 和 __exit 宏
#include <linux/moduleparam.h>


static int a = 0;
static int arry[5] = {0};
static int arry_size;
static char str1[10] = {0};


module_param(a, int, S_IRUGO);
MODULE_PARM_DESC(a, "e.g:a=1");

module_param_array(arry, int, &arry_size, S_IRUGO);
MODULE_PARM_DESC(arry, "e.g:arry=1, 2, 3");

module_param_string(str, str1, sizeof(str1), S_IRUGO);
MODULE_PARM_DESC(str, "e.g:str=hello");


static int __init mod_a_init(void)
{
    int i = 0;
    printk("a is %d\n", a);

    for(i = 0; i < arry_size; i++) {
        printk("arr[%d] is %d\n", i, arry[i]);
    }

    printk("arry_size is %d\n", arry_size);

    printk("str1 is %s\n", str1);

    return 0;   
}

static void __exit mod_a_exit(void)
{
    printk(KERN_INFO "Goodbye!\n");
}

module_init(mod_a_init);
module_exit(mod_a_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
