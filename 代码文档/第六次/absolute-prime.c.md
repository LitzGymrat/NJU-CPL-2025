# absolute-prime.c

**文件路径**: `C:\C_language\nju_oj\第六次\absolute-prime.c`

**文件类型**: C 文件

## 代码内容

```c
    #include <stdio.h>
    #include <math.h>
    //1.编写判定素数的函数
    //2.编写判断翻转后是否为素数的函数
    //作为辅助函数：封装思想
    //3.编写判断绝对素数的函数：用一个计数＋循环

    int prime_check(int n){
        //1不是素数，额外处理
        if(n == 1) return 0;
        int flag = 1; 
        for (int i = 2; i <= sqrt (n + 0.5); i++) {
        if (n % i == 0) {
            flag = 0;
            break;//出现问题后及时跳出循环：early return
        }
    }
        return flag;
    }

    int turned_prime_check(int n){
        int result = 0;
        while(n != 0){
            //利用余数性质处理数字翻转/位数处理
            result = result * 10 + n % 10;
            n /= 10;
        }
        return prime_check(result);
    }

    int abs_prime_check(int n){
        return (turned_prime_check(n) && prime_check(n)) ? 1 : 0;
    }
    int main(){
        int n;
        scanf("%d",&n);
        int num = 0;
        //1不是素数，从2开始循环
        for(int i = 2;i<=n;i++){
            if(abs_prime_check(i)) num++;

        }
        printf("%d\n",num);
        return 0;
    }
```
