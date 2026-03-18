# b-ternary-2.c

**文件路径**: `C:\C_language\nju_oj\第四次\b-ternary-2.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>//ctype处理数据分类


int decimal_check(char* num){
    //空字符总是在字符串末尾
    //%s跳过空字符/换行符，停止
    int check = 1;
    int i = 0;
    if (num[i] != '-' && !isdigit(num[i])){
        //首位专门拎出来检查
        check = 0;
        return check;
    }
    i++;
    while(num[i] != '\0'){//遍历字符串
        //负号只能在首位的检查
        //用i++时慎重，一次i++会+1
        if(!isdigit(num[i])){
            check = 0;
            break;
        }
        i++;//补足i++
    }
    return check;//return 在函数外部
}

char* decimal_ternary_trans(char* num){
    //先把代码写简单：做高层抽象的预判分析与架构
    //1.转换出一个十进制数以供解析计算
    int decimal = atoi(num);
    int remainder = 0,i = 0;
    if(decimal == 0){
        //0会出什么岔子？
        //忌返回原指针，创建一个新字符串处理
        //返回原指针，由于原指针需要被释放，再返回可能会导致doublefree,返回一个新的
        char* result = (char*)calloc(2,sizeof(char));
        result[0] = '0';
        result[1] = '\0';
        return result;
    };//int 与数字比较 返回原指针的慎重
    if(decimal < 0) decimal *= -1;
    //2.创建一个临时存放倒序的缓冲区
    char* temp = (char*)calloc(32,sizeof(char));
    //字符串与数字割裂，怎么办？那就分开处理，引入中间变量
    //想清楚，如果陷入复杂逻辑就别用递归
    //3.转换为普通三进制 ， 平衡三进制
    while(decimal != 0){
        remainder = decimal % 3;
        decimal = decimal / 3;
        //为了处理起来方便，先倒序排列，后续再处理
        //但是要区分数字和字符
        //能直接处理就不转换！两步-一步
        switch(remainder){
            case 0:
            //反向填充从i++（索引1）开始：给空字符留个位；直接在索引中用++简洁
                temp[i++] = '0';
                break;
            case 1:
                temp[i++] = '1';
                break;
            case 2:
                temp[i++] = 'Z';
                //进位的数学本质：下一个余数+1！2换为-1后 减少3的n-1次方乘3，加回3的n次方，n++即可
                decimal++;
                break;


    }
}

    //5.反转：处理负数的情况
    //长度：索引+2
    char* result = (char*)calloc(i+2,sizeof(char));
    int j = 0;
    while(i > 0){
        //此时i是len，从i-1开始遍历
        result[j] = temp[i-1];
        j++;
        i--;
    }
    //注意上次遍历的终点，尤其是有++时，到了最后一个索引+1---直接用j
    result[j] = '\0';//malloc（未初始化）或手动赋值需要手动添空字符
    j = 0;
    if(atoi(num) < 0){
        while(result[j] != '\0'){
            if(result[j] == '1') result[j] = 'Z';
            else if(result[j] == 'Z') result[j] = '1';//2选一选择的条件 使用else if 否则回互相覆盖
            j++;//留意j++!
        }

    }
    free(temp);
    return result;
    //释放内存 在return 前
    


}//变量名目的清晰
   
int main(){
    int row = 0;
    scanf("%d",&row);
    for(int i = 0;i<row;i++){
  
       char* nums = (char*)calloc(16,sizeof(char));
        if(!nums) exit(1);
        scanf("%s",nums);
        if(!decimal_check(nums)){//调用函数的括号！
            puts("Radix Error");
            //错误退出也留神内存释放！
            free(nums);
            continue;//break是直接跳出循环需要再次循环应用continue
        }
        char* result = decimal_ternary_trans(nums);
        printf("%s\n",result);
        free(nums);
        free(result);
        // free(decimal_ternary_trans(nums));//函数返回的指针也需要释放
        //但是不是这样释放，这样就调用了两次函数 需要把第一次的保存下来进行释放。
    }
    return 0;
}
```
