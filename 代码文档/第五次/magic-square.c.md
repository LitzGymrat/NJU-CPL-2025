# magic-square.c

**文件路径**: `C:\C_language\nju_oj\第五次\magic-square.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
//1.幻方生成函数：传入一个二维幻方数组，维度
//函数内部
//1.填充1
//一步步填充，计算新的索引，对新的索引进行条件判断，若符合条件则填充进入
//对填充完成进行判断：跳出循环
//!!核心！对索引进行处理+判断！
void magic_square(int square[][9],int n){
    int new_i = 0;
    int new_j = (n / 2) ;//维度是n，但是数组索引是0到n-1，第一个1的索引是 n/2
    
        for(int i=1;i<=n*n;i++){//填充一到n^2的连续数字
            
            // if (k==0){
            //     k++;
            //     i++;//for中的i也要一起跳过0！但是i自增后循环会有调整！
            // }       //留意循环体中变化！
            //避免修改循环体中的i
            square[new_i][new_j] = i;

            //使用模运算处理边界！

            int old_i = new_i;
            int old_j = new_j;

            new_i = (new_i - 1 + n) % n;
            new_j = (new_j + 1) % n;

            if(square[new_i][new_j] != 0){
                new_i = (old_i + 1) % n;
                new_j = old_j;
            }



            // int old_i = new_i;
            // int old_j = new_j;
            // new_i -= 1;
            // new_j += 1;
            // if(new_i < 0) new_i = n-1;
            // if(new_j > n-1) new_j = 0;
            // //不同条件分别处理
            // //跳出边界且相应位置不为空

            

            // if(square[new_i][new_j] != 0){
            //     new_i = old_i + 1;
            //     new_j = old_j;
                
            // }
            // if(new_i < 0) new_i = n-1;
            // //特殊边界检查
            
            // if(new_j > n-1) new_j = 0;
        }
    
}


//主函数
//读取维度
//构建999*999维度幻方数组，并初始化为全0
//导入函数
//遍历打印
int main(){
    int square[9][9];//数组大小：留意栈溢出，在本地设小一点，到oj放大，注意初始化也要改！
    for(int i=0;i<9;i++){//到oj中改为0999
        for(int j=0;j<9;j++){
            square[i][j] = 0;
    }
    }
    int n;
    scanf("%d",&n);
    magic_square(square,n);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            printf("%d",square[i][j]);
            if(j != n-1) printf(" ");
    }
    printf("\n");
    }
    return 0;
}
```
