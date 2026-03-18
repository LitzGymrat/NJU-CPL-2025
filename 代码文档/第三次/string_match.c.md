# string_match.c

**文件路径**: `C:\C_language\nju_oj\第三次\string_match.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>


int main(){
    
    int n;
    scanf("%d",&n);
    //整数除法自带去小数->取特定位数
    //字符串数组 char* []
    static char *ones [] = {
  "zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
  "ten", "eleven", "twelve", "thirteen", "fourteen",
  "fifteen", "sixteen", "seventeen", "eighteen", "nineteen"};
    static char *tens [] = {
  "zero", "ten", "twenty", "thirty", "forty", 
  "fifty", "sixty", "seventy", "eighty", "ninety"};
    //复杂的条件判断？分解！有规则的组合！！
    //对输入进行不断的更新，适配进一步的判断
    //单独处理0，因为有百，十时都不用0，以免扰乱后续
    if(!n){
        printf("zero\n");
        return 0;
    }
    //1.是否有百位？
    if(n / 100){
        printf("%s hundred ",ones[n / 100]);
        n %= 100;
         //2.有百位，是否还有个/十位 and 通过组合规则进行花粉
        if(n){
            printf("and ");
        }
    }
   //3.是否小于20？是否有十位？ 是否还有个位 -?
    if(n > 0 && n < 20){//for循环；if条件判断划分留意数组边界情况：20是归到tens中的
        printf("%s\n",ones[n]);
    }else if(n >= 20){//else if注明条件 更清醒的划分
        printf("%s",tens[n / 10]);
        n %= 10;
        if(n){
            printf("-%s\n",ones[n]);
        }
    }

    
    return 0;
}
```
