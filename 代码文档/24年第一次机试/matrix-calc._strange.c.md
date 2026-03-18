# matrix-calc._strange.c

**文件路径**: `C:\C_language\nju_oj\24年第一次机试\matrix-calc._strange.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>

//运算函数

//1.矩阵乘法
void matrix_mul(long long int A[][100],long long int B[][100],long long int result[][100],int n){

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            
            for(int k=0;k<n;k++){
                //点乘累加
                result[i][j] += A[i][k] * B[k][j];
            }
    }
    }




}
//2.矩阵加法
void matrix_add(long long int A[][100],long long int B[][100],long long int result[][100],int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            result[i][j] = A[i][j] + B[i][j];
            
    
    }
    }
}
//3.矩阵减法
void matrix_minus(long long int A[][100],long long int B[][100],long long int result[][100],int n){
    for(int i=0;i<n;i++){
        //复制黏贴时的自增别忘了修改！
        for(int j=0;j<n;j++){
            result[i][j] = A[i][j] - B[i][j];
    
    }
    }
}
//4.矩阵转置
void matrix_trans(long long int A[][100],long long int result[][100],int n){
    
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            result[i][j] = A[j][i];
            
    
    }
    }
}



//主函数
int main(){
    int op,n;
    scanf("%d",&op);
    scanf("%d",&n);
    long long int result[100][100];
    long long int A[100][100];
    long long int B[100][100];
    for(int i=0;i<100;i++){
        for(int j=0;j<100;j++){
         A[i][j] = 0;
         result[i][j] = 0;
         B[i][j] = 0;
    }
    }
    //读取A
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
         scanf("%lld",&A[i][j]);
    }
    }
    
    //若非转置，读取B
    
    if(op != 4){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                scanf("%lld",&B[i][j]);
    }
    }
    }
    //我求你了！break!
    switch(op){
        case 4:
            matrix_trans(A,result,n);
            break;
        case 1:
            matrix_add(A,B,result,n);
            break;
        case 2:
            matrix_minus(A,B,result,n);
            break;
        case 3:
            matrix_mul(A,B,result,n);   




    }
    //打印结果
    //考场空格可能最后有可能没有，具体处理
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                printf("%lld",result[i][j]);
                printf(" ");
    }
    printf("\n");
    }

    
}

```
