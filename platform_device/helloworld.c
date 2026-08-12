#include <linux/module.h>   // 所有模块必须包含
#include <linux/kernel.h>   // 用于 printk
#include <linux/init.h>     // 用于 __init 和 __exit 宏

// 模块初始化函数，加载时执行
static int __init hello_init(void)
{
    printk(KERN_INFO "Hello, world! (module loaded)\n");
    return 0;   // 返回0表示成功
}

// 模块退出函数，卸载时执行
static void __exit hello_exit(void)
{
    printk(KERN_INFO "Goodbye, world! (module unloaded)\n");
}

// 注册初始化与退出函数
module_init(hello_init);
module_exit(hello_exit);

// 模块元信息（可选，但推荐）
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");
