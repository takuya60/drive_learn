/*
 * @Author: alientek example@email.com
 * @Date: 2025-12-20 21:55:41
 * @LastEditors: alientek example@email.com
 * @LastEditTime: 2026-01-21 13:00:15
 * @FilePath: /1_hello_world/helloworld.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>

static int major=0;
static int minor=0;
dev_t dev_id;
module_param(major,int,S_IRUGO);
module_param(minor,int,S_IRUGO);


static int param_init(void)
{   
    int ret;
    if(major){
        dev_id = MKDEV(major,minor);
        ret = register_chrdev_region(dev_id,1,"my_char_dev");
        if (ret<0){
            printk("error");
        }
    }else{
        // 这里用的是dev_id的地址
        ret= alloc_chrdev_region(&dev_id,0,1,"my_char_dev");
        if (ret<0){
            printk("error");
        }
        // 获取分配的设备号
        major=MAJOR(dev_id);
        minor=MINOR(dev_id);
    }
    printk("helloworld!\n"); 
    return 0;    
}
static void param_exit(void)
{
    unregister_chrdev_region(dev_id,1);
    printk("goodbyeworld\n");
}
module_init(param_init);
module_exit(param_exit);
MODULE_LICENSE("GPL");