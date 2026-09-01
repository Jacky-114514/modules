#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/init.h>   
#include <linux/slab.h>   
#include <linux/kobject.h> 

struct kobject *my_kobj_01;
struct kobject *my_kobj_02;
struct kset * my_kset;

struct kobj_type myktype;

int my_filter(struct kobject *kobj) {
    
    printk("%s", __func__);

    if (strcmp(kobj->name, "my_kobj_01") == 0) {
        return 0;
    }

    return 1;
}

const char *my_name(struct kobject *kobj) {
    return "my_kset";
}

int my_uevent(struct kobject *kobj, struct kobj_uevent_env *env) {

    add_uevent_var(env, "MY_DEVICE=%s", "TOPEET");

    return 0;
}

static struct kset_uevent_ops my_uevent_ops = {
    .filter = my_filter,
    .uevent = my_uevent,
    .name = my_name,
};



static int __init mkboj_init(void)
{
    int ret;

    my_kset = kset_create_and_add("my_kset", &my_uevent_ops, NULL);

    my_kobj_01 = kzalloc(sizeof(struct kobject), GFP_KERNEL);
    my_kobj_01 -> kset = my_kset;
    ret = kobject_init_and_add(my_kobj_01, &myktype, NULL, "%s", "my_kobj_01");

    my_kobj_02 = kzalloc(sizeof(struct kobject), GFP_KERNEL);
    my_kobj_02 -> kset = my_kset;
    ret = kobject_init_and_add(my_kobj_02, &myktype, NULL, "%s", "my_kobj_02");

    kobject_uevent(my_kobj_01, KOBJ_CHANGE);
    kobject_uevent(my_kobj_02, KOBJ_ADD);

    return 0;   
}

static void __exit mkboj_exit(void)
{
    kobject_put(my_kobj_01);
    kset_unregister(my_kset);

}

module_init(mkboj_init);
module_exit(mkboj_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple mkobj kernel module");
