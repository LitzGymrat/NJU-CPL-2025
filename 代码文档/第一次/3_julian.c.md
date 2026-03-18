# 3_julian.c

**文件路径**: `C:\C_language\nju_oj\第一次\3_julian.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
int main(){
    int year,month,day;
    scanf("%d %d %d",&year,&month,&day);
    int a = (14 - month)/12;
    int y = year + 4800 - a;
    int m = month + 12*a - 3;
    int julian = day + (153*m + 2)/5 + 365*y + (y/4) - (y/100) + (y/400) - 32045;
    printf("%d\n",julian);
    return 0;
}
//(int)((153*m + 2)/5)整数除法已经完成向下取整。。
//d多余变量
```
