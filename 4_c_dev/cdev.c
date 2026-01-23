/*
 * @Author: alientek example@email.com
 * @Date: 2025-12-20 21:55:41
 * @LastEditors: alientek example@email.com
 * @LastEditTime: 2026-01-21 17:39:47
 * @FilePath: /1_hello_world/helloworld.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>

#include <linux/cdev.h>
#include <linux/device.h>
// static int major=0;
// static int minor=0;
// module_param(major,int,S_IRUGO);
// module_param(minor,int,S_IRUGO);

dev_t dev_id;
struct  cdev m_cdev;

struct class *class;
struct device *device;

static int m_dev_open (struct inode *inode, struct file *file){
    printk("this is open\n");
    return 0;
}
static ssize_t m_dev_read(struct file *file, char __user *buf, size_t size, loff_t *off){
    printk("this is read\n");
    return 0;
}
static ssize_t m_dev_write(struct file *file, const char __user *buf, size_t size, loff_t *off){
    printk("this is write\n");
    return 0;
}

static struct  file_operations m_ops={
    .owner=THIS_MODULE,
    .open =m_dev_open,
    .read=m_dev_read,
    .write=m_dev_write
};



static int moudle_init(void)
{   
    int ret;

    // 这里用的是dev_id的地址
    ret= alloc_chrdev_region(&dev_id,0,1,"my_char_dev");
    // 获取分配的设备号
    int major=MAJOR(dev_id);
    int minor=MINOR(dev_id);
    printk("helloworld!\n"); 

    m_cdev.owner=THIS_MODULE;
    cdev_init(&m_cdev,&m_ops);
    cdev_add(&m_cdev,dev_id,1);

    class=class_create(THIS_MODULE,"test");
    device=device_create(class,NULL,dev_id,NULL,"test");
    
    return 0;    
}
static void moudle_exit(void)
{
    cdev_del(&m_cdev);
    unregister_chrdev_region(dev_id,1);
    printk("goodbyeworld\n");
}
module_init(moudle_init);
module_exit(moudle_exit);
MODULE_LICENSE("GPL");