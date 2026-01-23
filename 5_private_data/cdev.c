/*
 * @Author: alientek example@email.com
 * @Date: 2025-12-20 21:55:41
 * @LastEditors: alientek example@email.com
 * @LastEditTime: 2026-01-23 21:19:16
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
struct m_dev{
    dev_t dev_id;
    int major;
    int minor;
    struct cdev m_cdev;
    struct class *m_class;
    struct device *m_device;
    char kbuf[32];
};
struct m_dev dev1;
struct m_dev dev2;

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
    file->private_data = container_of(inode->i_cdev ,struct m_dev ,m_cdev);
    return 0;
}
static ssize_t m_dev_read(struct file *file, char __user *buf, size_t size, loff_t *off){
    printk("this is read\n");
    struct m_dev *dev_test =(struct m_dev *)file->private_data;
    if(copy_to_user(buf,dev_test->kbuf,strlen(dev_test->kbuf))<0){
        printk("read error\n");
        return -1;
    }
    return 0;
}
static ssize_t m_dev_write(struct file *file, const char __user *buf, size_t size, loff_t *off){
    printk("this is write\n");
    struct m_dev *dev_test =(struct m_dev *)file->private_data;
    if(copy_from_user(dev_test->kbuf ,buf ,size)<0){
        printk("write error\n");
        return -1;
    }
    return 0;
}




static int moudle_init(void)
{   
    int ret;

    // 这里用的是dev_id的地址
    // 有两个设备 分配两个设备号
    ret= alloc_chrdev_region(&dev1.dev_id,0,2,"my_char_dev");
    if (ret<0){
        printk("dev_id allo error");
        return 0;
    }
    // 获取分配的设备号
    dev1.major = MAJOR(dev1.major);
    dev1.minor = MINOR(dev1.minor);
    printk("hello dev 1 !\n"); 

    dev1.m_cdev.owner=THIS_MODULE;
    cdev_init(&dev1.m_cdev,&m_ops);
    cdev_add(&dev1.m_cdev,dev1.dev_id,1);

    dev1.m_class=class_create(THIS_MODULE,"test1");
    dev1.m_device=device_create(dev1.m_class,NULL,dev1.dev_id,NULL,"test1");
    // ----------------- 设备2 -----------------
    //这里不用重新申请了，因为一开始就申请了两个，主设备号一样，从设备号直接加1
    dev2.major = MAJOR(dev1.major);
    dev2.minor = MINOR(dev1.minor+1);
    printk("hello dev 2 !\n"); 
    // 注册设备
    dev2.m_cdev.owner=THIS_MODULE;
    cdev_init(&dev2.m_cdev,&m_ops);
    cdev_add(&dev2.m_cdev,dev1.dev_id+1 ,1);
    // 创建设备节点 类的名字不一样
    dev2.m_class=class_create(THIS_MODULE,"test2");
    dev2.m_device=device_create(dev1.m_class,NULL,dev1.dev_id,NULL,"test2");
    return 0;    
}
static void moudle_exit(void)
{
    device_destroy(dev2.m_class,dev2.m_device);
    device_destroy(dev2.m_class,dev2.m_device);

    class_destroy(dev2.m_class);
    class_destroy(dev1.m_class);
    
    cdev_del(&dev1.m_cdev);
    cdev_del(&dev2.m_cdev);

    unregister_chrdev_region(dev1.dev_id,2);
    printk("goodbyeworld\n");
}
module_init(moudle_init);
module_exit(moudle_exit);
MODULE_LICENSE("GPL");