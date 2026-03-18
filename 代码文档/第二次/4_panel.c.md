# 4_panel.c

**文件路径**: `C:\C_language\nju_oj\第二次\4_panel.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int main(){
    char str[250];
    int W;
    char ID[51];//数组就是数组 char* ID[]：储存char*类型的数组：指针数组 可用来储存多个字符串（本质为一串地址）
    char Username[51];
    char Email[51];
    scanf("%d",&W);//取地址符
    //处理换行符
    getchar();
    //两行：两个换行符：处理了一个，第二行仍然有。
    //否则fgets会读取到遗留的换行符！这并非我们想要的数据！
    fgets(str,sizeof(str),stdin);
    //再次处理换行符
    str[strcspn(str,"\n")] = '\0';//双引号传入字符串字面量 赋值为空字符。
    //1.手动解析
    //动态索引遍历法
    //ID解析
    // int pos = 0,index = 0;
    // while(str[pos] != ','){
    //     ID[index] = str[pos];
    //     index ++;
    //     pos ++;
    // }
    // pos ++;
    // index = 0;
    // //Username解析
    // while(str[pos] != ','){
    //     Username[index] = str[pos];
    //     index ++;
    //     pos ++;
    // }
    // pos ++;
    // index = 0;
    // //Email解析
    // while(str[pos] != '\0'){
    //     Email[index] = str[pos];//复制后的参数更改!
    //     index ++;
    //     pos ++;
    // }
    //strtok 专业字符分割。
    //1.找到第一个分隔符 转换为'\0'
    //2.返回token起始地址
    //3.记住当前位置供下次调用。
    //字符串的相互赋值用strcpy
    char* token = strtok(str,",");//要求传入字符串字串字面量指针：双引号；单引号本质：int
    strcpy(ID,token);
    //第二次传入NULL即可
    token = strtok(NULL,",");
    strcpy(Username,token);
    
    token = strtok(NULL,",");
    strcpy(Email,token);
    //单引号标示单个字符 字符字面量 本质是一个int值
    //双引号标示字符串字面量 是一个地址
    //token是栈上的内存。并非malloc。

    
    


    printf("| ID       | %-*.*s |\n",W,W,ID);//-N：左对齐；%-8s：左对齐 宽度为8：最少输出8 多了不截断；精度为8：最大字符数最多输出8，多了截断
    printf("| Username | %-*.*s |\n",W,W,Username);//* 表示由参数指定
    printf("| Email    | %-*.*s |\n",W,W,Email);//别忘了换行！
//     | ID       | 1144      |
// | Username | En Xi     |
// | Email    | my@e.mail |
    return 0;
}





```
