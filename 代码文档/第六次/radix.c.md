# radix.c

**文件路径**: `C:\C_language\nju_oj\第六次\radix.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <string.h>

//1.编写一个任意进制转十进制函数
//2.编写一个运算检验函数
//3.主函数for循环遍历判断，判断到了直接跳出，返回相应进制值，没有就输出0.

int trans_to_decimal(char* n,int r){
    int is_negetive = 0;
    //字符转数字进行操作
    
    int start = 0;
    if(n[0] == '-') {
        //有负数时，字符串遍历的起始点也要调整
        start = 1;
        is_negetive = 1;
    }
    
    int result = 0;
    int len = strlen(n);
//检查相应进制是否合法
//进制运算的前提：相应数字在进制中合法，需要额外检查！

    for(int i=0;i<len;i++){
        int digit = n[i] - '0';
        if(digit >= r){
            return 404;
        }
    }
    //一共进行len次幂指转换运算，而非Num次
    for(int i = start;i<len;i++){
        //进制的顺序，低位到高位留意：从len - 1开始
        //字符转数字处理：利用连续性，减去'0'
        //字符不可直接运算！设置中间变量Digit
        int digit = n[i] - '0';
        //使用整数乘法，避免浮点数溢出：进制转换的算法
        result = result * r + digit;//下次 = 上次 * 进制数 + 下一位数字
        //保证相应位数都能乘相应次幂
        //在相应位数的数乘以相应的次幂，加起来。
    }
    return (is_negetive) ? (-1) * result : result;
}

int decimal_multiply_check(int a,int b,int c){
    //检查相应进制是否合法
    if(a==404 || b==404 || c== 404) return 0;
    return (a*b == c) ? 1 : 0;
}

int main(){
    char a[5] = {0},b[5] = {0},c[5] = {0};
    scanf("%s %s %s",a,b,c);
    int r = 0;
    for(int i = 2;i<=40;i++){
        if(decimal_multiply_check(trans_to_decimal(a,i),trans_to_decimal(b,i),trans_to_decimal(c,i))){
            r = i;
            break;
        }
    }
    printf("%d\n",r);
    return 0;
}
```
