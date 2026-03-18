# 5_pai.c

**文件路径**: `C:\C_language\nju_oj\第一次\5_pai.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <math.h>
int main(){
    double P_1,P_2;
    double n = pow(5280,3);//直接溢出 采用Pow运算 整型容易溢出 pow返回double类型 采用double
    double m = pow((236674 + 30303*sqrt(61)),3);//直接溢出 采用Pow运算 //复杂算式拆解 保证 可读性 sqrt的小数部分 若直接赋值给Int会出问题
    P_1 = log(n * m +744) / sqrt(427);
    P_2 = 4 * 6*atan(1.0 / 8.0) + 2*atan(1.0 / 57.0) + atan(1.0 /239.0);
    printf("%.15f\n%.15f\n",P_1,P_2);
    return 0;
}
//log 默认ln

```
