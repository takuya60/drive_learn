/*
 * @Author: alientek example@email.com
 * @Date: 2025-12-20 21:55:41
 * @LastEditors: alientek example@email.com
 * @LastEditTime: 2026-01-17 19:52:46
 * @FilePath: /1_hello_world/helloworld.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/moduleparam.h>

static int a=0;
static int arr_man[24]={0};
static int arr_man_count;
module_param(a,int,S_IRUGO);
module_param_array(arr_man,int,&arr_man_count,444);

MODULE_PARM_DESC(a,"e.g: a=1");

static int param_init(void)
{   
    if (a==1){
    printk("manba out");
    }
    printk("helloworld!\n");
    return 0;    
}
static void param_exit(void)
{
    printk("goobyeworld\n");
}
module_init(param_init);
module_exit(param_exit);
MODULE_LICENSE("GPL");