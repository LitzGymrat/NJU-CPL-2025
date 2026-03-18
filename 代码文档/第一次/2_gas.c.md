# 2_gas.c

**文件路径**: `C:\C_language\nju_oj\第一次\2_gas.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
int main(){
    const double R = 8.314;
    double P,L,T;
    scanf("%lf %lf %lf",&P,&L,&T);
    double V = L*L*L;
    double n = (P*V)/(R*T);
    printf("%.4e\n",n);
    return 0;
}
//%e %E：科学计数法占位符 
//保留 5 位有效数字：科学计数法情况下：保留4位小数
//仔细检查测试样例
//常量也分类型

```
