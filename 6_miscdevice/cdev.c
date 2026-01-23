/*
 * @Author: alientek example@email.com
 * @Date: 2025-12-20 21:55:41
 * @LastEditors: alientek example@email.com
 * @LastEditTime: 2026-01-23 21:32:39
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
#include <linux/miscdevice.h>

struct miscdevice misc_dev={
    .minor=MISC_DYNAMIC_MINOR,
    .name="test",
    .fops=&m_ops
};


static struct  file_operations m_ops={
    .owner=THIS_MODULE,
    .open =m_dev_open,
    .read=m_dev_read,
    .write=m_dev_write
};

// static int major=0;
// static int minor=0;
// module_param(major,int,S_IRUGO);
// module_param(minor,int,S_IRUGO);



static int m_dev_open (struct inode *inode, struct file *file){
    printk("this is open\n");
    // 这个很重要 尤其是这个cotainer函数  后面这个inod 就是应用层打开的节点
    return 0;
}
static ssize_t m_dev_read(struct file *file, char __user *buf, size_t size, loff_t *off){
    printk("this is read\n");
    struct m_dev *dev_test =(struct m_dev *)file->private_data;

    return 0;
}
static ssize_t m_dev_write(struct file *file, const char __user *buf, size_t size, loff_t *off){
    printk("this is write\n");
    struct m_dev *dev_test =(struct m_dev *)file->private_data;

    return 0;
}




static int moudle_init(void)
{   
    int ret;
    ret =misc_register(&misc_dev);
    return 0;    
}
static void moudle_exit(void)
{
    misc_deregister(&misc_dev);
    printk("goodbyeworld\n");
}
module_init(moudle_init);
module_exit(moudle_exit);
MODULE_LICENSE("GPL");