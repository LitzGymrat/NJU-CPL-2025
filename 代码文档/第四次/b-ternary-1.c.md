# b-ternary-1.c

**文件路径**: `C:\C_language\nju_oj\第四次\b-ternary-1.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>//用于处理类型输入分类的ctype
#include <stdlib.h>
#include <math.h>
int ternary_check(char* nums){
    //恒不变的审查标准：const
    
    int len = strlen(nums);
    for(int i=0;i<len;i++){
        int check = 1;

        if(!isalpha(nums[i]) && !isdigit(nums[i])){
            check = 0;
            return check;
        }

        if(isalpha(nums[i])){//分类处理
            if (nums[i] != 'Z'){
                check = 0;
                return check;
            }
        }
        else if(isdigit(nums[i])){
            if(nums[i] != '1' && nums[i] != '0'){
                check = 0;
                return check;
            }

        }




    }
    //处理完错误情况后，正常解释也要输出返回值！
    return 1;
}

int ternary_trans_to_10(char* nums){
    int len = strlen(nums);
    int result = 0;
    for(int i = 0;i < len;i++){
        switch(nums[len-i-1]){//进制转换：从低位到高位，循环的方向！和读取方向不同！
            case 'Z':
                result += (-1) * pow(3,i);//^是异或运算符！，采用pow运算
                break;
            case '1':
                result += pow(3,i);
                break;
            case '0':
                break;
        }

    }
    return result;
}
int main(){

    int row = 0;
    scanf("%d",&row);
    for(int i = 0;i<row;i++){
        char* nums = (char*)calloc(16,sizeof(char));
        if(!nums) exit(1);
        scanf("%s",nums);
        if(!ternary_check(nums)){//调用函数的括号！
            puts("Radix Error");
            //错误退出也留神内存释放！
            free(nums);
            continue;//break是直接跳出循环需要再次循环应用continue
        }
        printf("%d\n",ternary_trans_to_10(nums));
        free(nums);
    }
    return 0;
}
```
