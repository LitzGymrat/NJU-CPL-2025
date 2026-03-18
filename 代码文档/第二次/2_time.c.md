# 2_time.c

**文件路径**: `C:\C_language\nju_oj\第二次\2_time.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
int main(){
    char month[20];
    int day,year;
    int hour,minute,second;
    char weekday[10];
    scanf("%s %d %d %s %d %d %d",month,&day,&year,weekday,&hour,&minute,&second);//字符数组不需取地址符
    printf("%.3s %.3s %02d %02d:%02d:%02d %04d\n",weekday,month,day,hour,minute,second,year);
    return 0;
}

//%02d保证2位，不足补0；%.3s输出字符串前3位
//铭记return 0;输出换行符

//Www Mmm dd hh:mm:ss yyyy

// Www: 3-letter abbreviated day of the week
// Mmm: 3-letter abbreviated month name
// dd: 2-digit day of the month
// hh: 2-digit hour
// mm: 2-digit minute
// ss: 2-digit second
// yyyy: 4-digit year//
```
