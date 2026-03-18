# bit.c

**文件路径**: `C:\C_language\nju_oj\第五次\bit.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

//汉明权重函数
int popcount(int a){
    int count = 0;//维护一个计数变量
    while(a){
        if(a & 1) count++;
        a >>= 1;//复合赋值运算符是>>= / <<=!
    }
    return count;
}

//右移函数
int main(){
    int a,b;
    scanf("%d %d",&a,&b);
    printf("%d\n",a&b);//按位与
    printf("%d\n",a|b);//按位或
    printf("%d\n",a^b);//按位异或（不是幂！） a^a = 0,a^0 = a，可用于寻找落单的数
    printf("%d\n",~a);//按位取反

    printf("%d\n",a<<b);//左移运算：乘2的b次方幂
    printf("%d\n",a>>b);//右移运算：除以2的b次方幂
    printf("%d\n",(a>>b) & 1);//获取第b位（0为第一个编号）
    printf("%d\n",popcount(a));
    return 0;
}
```
