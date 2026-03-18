# 4_sensor.c

**文件路径**: `C:\C_language\nju_oj\第一次\4_sensor.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <string.h>
int main(){
    char name[21];//1.字符串 字符数组：表明总容量（从1开始计数），20个字符需要预留21个位置，留一个\0
    int pre;
    double frac,factor;
    char unit;
    scanf("%s %d %lf %lf  %c",name,&pre,&frac,&factor,&unit);//2.字符串不需取地址符，本身代表起始地址
    double conv = (pre + frac) * factor;                    //3.读取字符前加空白防止读取到空格 告诉scanf进行跳过
    char new_unit = unit - 32;
    double sciEexp = pre + frac;
    if (strlen(name) < 2){
        printf("%s: %d (%.5f) | %.5e %.5f %c\n",name,pre,frac,sciEexp,conv,new_unit);
    }
    else {
        printf("%c%c: %d (%.5f) | %.5e %.5f %c\n",name[0],name[1],pre,frac,sciEexp,conv,new_unit);
    }
    //4.考虑题目中的各种情况代入检查：如果不足两个字符会发生什么？！！(边界情况考察)访问空 陷阱，可能导致非法内存调用。需要进行分类处理
    return 0;
}
//5.正确的逻辑应该是改变控制流（用 if-else），而不是改变数据：

// 正确的方式：根据条件选择不同的打印行为

    // 如果名字够长，就打印前两个字符
    //且当名称不足两字母时，应该输出完整名称（而不是强行输出两个字符）。
    //你现在没有冒号，也会在长度为 1 时打印一个不可见的 '\0' 字符
    //6。仔细比对内容：冒号等是否会被打印
    //7.科学计数法：注意大小写；先测试再提交。

```
