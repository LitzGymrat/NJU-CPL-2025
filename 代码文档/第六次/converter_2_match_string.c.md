# converter_2_match_string.c

**文件路径**: `C:\C_language\nju_oj\第六次\converter_2_match_string.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
//1.构建不同类别的字符串数组
//2.:1.ones:0到19;2.tens:0到90 
//3正式判断
//1.判断是否为0
//2.判断是否为负数
//3.判断billion
//4.判断million
//5.判断thousand
//6.判断hundred
//7.判断十位，个位 注意and和-的使用。

int first = 1;//全局变量。函数内直接使用

static char* ones[] = {
  "zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
  "ten", "eleven", "twelve", "thirteen", "fourteen",
  "fifteen", "sixteen", "seventeen", "eighteen", "nineteen"};
static char* tens[] =  {
  "0", "1", "twenty", "thirty", "forty", 
  "fifty", "sixty", "seventy", "eighty", "ninety"};

void every_3_convert(long long int n){
    if(n / 100 != 0){
        if(!first){
            printf(" ");
            //若!first为真--first=0，留意first调整的时机：打印数字后！
        }
        printf("%s hundred",ones[n / 100]);//打印字符串而非数字
        first = 0;
        n %= 100;
        if(n != 0) printf(" and");
    }
    if(n>0 && n<20){
        if(!first){
            printf(" ");
            
        }
        printf("%s",ones[n]);//ones:直接做索引即可
        first = 0;
    }else if(n>=20){
        if(!first){
            printf(" ");
            
        }
        printf("%s",tens[n / 10]);
        first = 0;
        if(n % 10 != 0){
            //-前不需空格
            printf("-%s",ones[n % 10]);
        }
    }
}


int main(){
    long long int n;
    scanf("%lld",&n);
    if(!n){
        printf("zero\n");
        return 0;
    }
    if(n<0) {
        printf("minus");//负数后加空格。
        n = -n;
        //！int类型溢出问题！正数边界和负数边界差一位：用Longlong或者特殊处理！
        //负数处理完后处理first
        first = 0;
    }
    //负数处理完后进行调整，化归到正数情况

    if(n / 1000000000){
        if(!first){
            printf(" ");
            //都统一判断，一致性保证安全，！！判断疏漏问题。。
        }
        printf("%s billion",ones[n / 1000000000]);
        n %= 1000000000;
        first = 0;
    }
    if(n / 1000000){
        
        int million = n / 1000000;
        every_3_convert(million);
        printf(" million");
        n %= 1000000;
    }
    if(n / 1000){
        int thousand = n / 1000;
        every_3_convert(thousand);
        printf(" thousand");
        n %= 1000;
    }
    every_3_convert(n);
    //最后的换行符
    printf("\n");
    return 0;
}
```
