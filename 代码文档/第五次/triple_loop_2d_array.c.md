# triple_loop_2d_array.c

**文件路径**: `C:\C_language\nju_oj\第五次\triple_loop_2d_array.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

//1.编写矩阵运算：三重循环
//2.二维数组传参：必须指定列数：需要了解每行长度才可进行内存读取
void matrix_multiply(int A[][100],int B[][100],int C[][100],int m,int n,int p){
    for(int i=0;i<m;i++){
        for(int j=0;j<p;j++){
            C[i][j] = 0;//初始化为0
            for(int k=0;k<n;k++){
                //循环累加使用+=，否则会覆盖
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

//2.初始化三个二维数组（有上限）
int main(){
    int A[100][100],B[100][100],C[100][100];
    int m, n, p;
    //3.读取m,n,p 矩阵维度参数
    
    scanf("%d %d %d",&m,&n,&p);
    //4.二重循环分别读取两个矩阵
    
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            //构建好二维数组，放心大胆读,scanf%d会跳过换行符的！
        scanf("%d",&A[i][j]);
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<p;j++){//调整矩阵维度参数
            //构建好二维数组，放心大胆读,scanf%d会跳过换行符的！
        scanf("%d",&B[i][j]);
        }
    }
    //5.运算 不是传入具体的数啊喂，传入数组头地址
    matrix_multiply(A,B,C,m,n,p);

    //6.二重循环打印，一行一个换行符
    for(int i=0;i<m;i++){
        for(int j=0;j<p;j++){
            
        printf("%d ",C[i][j]);//别忘了空格捏
        }
        printf("\n");
    }

}



```
