# counting_sort.c

**文件路径**: `C:\C_language\nju_oj\第三次\counting_sort.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
//全局变量不允许函数调用，需要常量
//int* a = (int*)calloc(100005,sizeof(int));
//计数排序：对于较小的一系列整数，采用一些桶对各自进行计数
//利用数据本身的特点简化排序，空间换时间
//1.根据数据数量和范围创建一些桶

//2.桶和数组进行遍历：将数组中的值作为索引，桶中相应值+1，达到计数

//3.获取所需的值

int main(){
    int n;
    int count = 0;
    int* a = (int*)calloc(1000005,sizeof(int));//！！二十万减一
    if(!a) exit(1);
    int* bucket = (int*)calloc(1000005,sizeof(int));//！搞清楚数值范围！10的6次方
    //分配内存的检查！
    if(!bucket){
        free(a);
        exit(1);
    }
    scanf("%d",&n);
    //使用while + scanf进行循环读取至数组
    while(count < 2*n-1 && scanf("%d",&a[count]) == 1){
        count++;

    }
    int i = 0;
    while(a[i] != 0){
        bucket[a[i]]++;
        i++;
    }


    int single;
    for(int i = 0;i<100005;i++){//数组越界留神
        if(bucket[i] == 1) {
            single = i;//i表示某个数,bucket[i]表示数出现的次数。而非a[i]
            break;
        }
    }
    printf("%d",single);

    //释放内存！
    free(a);
    free(bucket);
    return 0;
}
```
