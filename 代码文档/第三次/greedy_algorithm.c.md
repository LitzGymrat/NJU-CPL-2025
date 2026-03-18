# greedy_algorithm.c

**文件路径**: `C:\C_language\nju_oj\第三次\greedy_algorithm.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
//函数名清晰反应作用
int shills_calculate(int n,int* classmates){//变量名清晰反映作用
    // int sum = 0;
    // int sum_minus = 0;
    // int result = 0;
    // for(int i = 1;i < n+1;i++){
    //     if(arr[i]){
    //         if(arr[i-1])sum_minus += i-1-sum;
    //         sum += arr[i-1];
    //         result += i-sum - sum_minus;


    //     }
    // }

    //条件滚雪球思想：每个变量名应有清晰实际物理意义:站起的人数，托的数量
    //贪心算法：每一步最优
    //当发现需要一直用if打补丁->退一步，重新思考模型
    int shills = 0;
    int stand_amount = 0;
    int deficit = 0;
    for(int i = 0;i < n+1;i++){//i遍历0到n的社恐值
        //若人数为0，跳过
        if( !classmates[i]) continue;
        if(i <= stand_amount){
            stand_amount += classmates[i];
            continue;
        }
        else if(i > stand_amount){
            deficit = i - stand_amount;//清晰实际意义：赤字
            shills += deficit;
            stand_amount += classmates[i] + deficit;//参数更新：站起来的同学和托
        }

    }




    return shills;
}
int main(){
    int n;
    // int arr[1000005];
    // char buffet[1000005];
    //大数组：在堆上动态分配内存，避免栈溢出风险
    //根据实际输入确定内存，更灵活
    //但是需要负起相应责任：释放内存防止内存泄漏
    scanf("%d",&n);
    //输入，与读取分离：先读到缓冲区 再逐步解析
    //scanf后处理换行符
    int* classmates = (int*)malloc((n+5)*sizeof(int));
    //结论：fgets不适合用于处理这种未知长度，可能很长可能很短的
    int i=0;
    while(i < n+1 && scanf("%d",&classmates[i])) i++;//未达上限且读取到值

    //一个数字可能不止一个字符！
    // char* buffet = (char*)malloc((n+10)*sizeof(char));//当然，缓冲区得足够大
    
    // //sizeof(buffet):仅一个地址的大小，需要额外计算总size
    // fgets(buffet,(n+1) * sizeof(char),stdin);
    // int count = 0;
    // //创建一个指针，记录解析的位置
    // char* current_pos = buffet;
    // //创建一个变量储存上次读取的字符数
    // int offset;
    // int num;//储存读到的值
    // while(count < n+1 && sscanf(current_pos,"%d%n",&num,&offset) == 1){//读取到n+1个数而不一定上限
    //     classmates[count] = num;
    //     count ++;
    //     current_pos += offset;//向前移动上一步解析的字符数
    // }
    int result = shills_calculate(n,classmates);
    printf("%d\n",result);


    //释放内存

    free(classmates);
    return 0;

    
}
```
