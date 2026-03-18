# 6_dynamic_programming.c

**文件路径**: `C:\C_language\nju_oj\第一次\6_dynamic_programming.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

#include <stdlib.h>

int main(){
    int amount;
    scanf("%d",&amount);
    int *dp = (int *)malloc((amount+1) * sizeof(int));//动态分配数组内存 从0到amount amount+1大小
    int *path = (int *)malloc((amount+1) * sizeof(int));
    //初始化数组

    int coins[] = {1,5,10,20,50};
    for(int i=0;i <= amount;i++){
        dp[i] = amount + 1;//不可能达到的数量 普通数字不可
        path[i] = 0;
    }
    int cur = 0;
    dp[0] = 0;
    for (int j = 0;j <= amount-1;j++){
        cur = j;
        for (int i = 0;i<=4 ; i++){
            
            if (cur + coins[i]<= amount){
                 if (dp[cur + coins[i]] > dp[cur] + 1){
                    //dp中储存的是每个金额对应的最优次数，仅当dp更新时，path更新，二者同步记录最优词数
                    dp[cur + coins[i]] = dp[cur] + 1;
                    path[cur + coins[i]] = coins[i];
                 };//fmin用于比较double类型
                //到达某个金额:cur _ coins[i]
            }
            else{
                continue; //不许需要多余的else continue 结束后自然继续循环
            }
        
    }
}   
    int current_amount = amount;
    int *result = (int *)malloc((dp[amount]) * sizeof(int));//数组最大数量不一定是最省空间的，根据实际迭代次数计算
    int i = 0;
    while(current_amount > 0){
        
        result[i] = path[current_amount];
        current_amount -= path[current_amount];
        i++;//i和j同时递增
        //注意！最后一个result数组元素赋值完后又自增了一次！

    }
    int n_1 = 0,n_5 = 0,n_10 = 0,n_20 = 0,n_50 = 0;//for循环内非main函数作用域，在外面定义
    for(int q = 0;q < i;q++){//q < i 防止溢出
        
        switch(result[q]){
            case(1):
                n_1++;
                break;
            case(5):
                n_5++;
                break;
            case(10):
                n_10++;
                break;
            case(20):
                n_20++;
                break;
            case(50):
                n_50++;
                break;
        }
    }
    
    //释放内存
    free(dp);
    free(result);
    free(path);
    printf("%d\n%d\n%d\n%d\n%d\n",n_50,n_20,n_10,n_5,n_1);//不可-1索引

    return 0;
}




//核心遍历实现
// for(int i=0;i<amount;i++){
//     int cur = i;
//     for(int j=0;j<4;j++){
//         if(cur+coins[j] <= amount){
//             if(dp[cur+coins[j]] > dp[cur] + 1){
//                 dp[cur+coins[j]] = dp[cur] + 1;
//                 path[cur+coins[j]] = coins[j];
//             }
//         }
//     }
// }

//回溯
// int i = 0;
// while(current_amount > 0){
//     result[i] = path[current_amount];
//     current_amount -= result[i];
//     i++;
// }


```
