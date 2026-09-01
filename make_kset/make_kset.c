#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/init.h>   
#include <linux/slab.h>   
#include <linux/kobject.h> 

struct kobject *my_kobj_01;
struct kobject *my_kobj_02;
struct kset * my_kset;

struct kobj_type myktype;

static int __init mkboj_init(void)
{
    int ret;

    my_kset = kset_create_and_add("my_kset", NULL, NULL);

    my_kobj_01 = kzalloc(sizeof(struct kobject), GFP_KERNEL);
    my_kobj_01 -> kset = my_kset;
    ret = kobject_init_and_add(my_kobj_01, &myktype, NULL, "%s", "my_kobj_01");

    my_kobj_02 = kzalloc(sizeof(struct kobject), GFP_KERNEL);
    my_kobj_02 -> kset = my_kset;
    ret = kobject_init_and_add(my_kobj_02, &myktype, NULL, "%s", "my_kobj_02");

    return 0;   
}

static void __exit mkboj_exit(void)
{
    kobject_put(my_kobj_01);
    kobject_put(my_kobj_02);
    kset_unregister(my_kset);

}

module_init(mkboj_init);
module_exit(mkboj_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple mkobj kernel module");
