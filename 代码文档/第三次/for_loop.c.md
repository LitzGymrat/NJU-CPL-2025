# for_loop.c

**文件路径**: `C:\C_language\nju_oj\第三次\for_loop.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

int main(){
    int n;
    unsigned long long int result = 0;
    scanf("%d",&n);
    //1.递推思想：利用上一次的阶乘求下一次的阶乘 
    
    //2，边算边模，防止数据溢出ab % c = (a%c * b%c) % c; a+b % c = (a%c + b%c) % c;
    unsigned long long current = 1;
    for(int i = 1;i<=n;i++){
        // current *= i % 10007;
        // current %= 10007;
        //简化为一行，运算完及时取模
        current = (current * (i % 10007)) % 10007;
        result += current % 10007;
    }
    printf("%llu",result % 10007);//unsigned llu

    return 0;
}
```
