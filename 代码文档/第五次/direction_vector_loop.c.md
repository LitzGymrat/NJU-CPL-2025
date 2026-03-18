# direction_vector_loop.c

**文件路径**: `C:\C_language\nju_oj\第五次\direction_vector_loop.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
//1.编写函数：传入雷矩阵，维度，定义好的结果矩阵，操作结果矩阵而非传出（不好处理）
void minecount_calculate(char mine[][100],char result[][100],int dim){
    //函数内部
    //1.定义二维方向向量：八个方向
    int direction_vec[8][2] = {{1,1},{1,0},{0,1},{0,-1},{-1,0},{-1,-1},{1,-1},{-1,1}};//内外都是花括号
    
    //检查花括号！
    //2.进入二重循环
    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){
            //3.判断是否为地雷，是地雷的话continue进入下一个
            if (mine[i][j] == '*'){
                result[i][j] = '*';
                continue;
            }
             //4.不是地雷：方向向量进行遍历：判断是否在边界内且是否为*，是的话在结果矩阵中自增。
            for(int k=0;k<8;k++){
                //分横纵坐标处理
                int new_i = i + direction_vec[k][0];
                int new_j = j + direction_vec[k][1];
                //4.不是地雷：方向向量进行遍历：判断是否在边界内且是否为*，是的话在结果矩阵中自增。
                if(new_i >= 0 && new_i <dim && new_j >= 0 && new_j <dim && mine[new_i][new_j] == '*'){
                    result[i][j]++;
                }
            }
        
            
    }
    
  
    //5.返回结果矩阵

}
}

//主函数
int main(){
    //1.读取维度
    int dim;
    //读取中有字符，应该用空格加%c读取。
    scanf("%d",&dim);
//2.分配雷矩阵，结果矩阵内存:100(毕竟传参需要确定列数)
//需要处理字符：char类型二维数组
    char mine[100][100];
    char result[100][100];
    for(int i=0;i<100;i++){
        for(int j=0;j<100;j++){
        result[i][j] = '0';
        mine[i][j] = '0';
    }
    }
//3.雷矩阵遍历读取
    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){
            //空格+%c
        scanf(" %c",&mine[i][j]);
        
    }
    }
    
//4.调用函数得到结果矩阵
minecount_calculate(mine,result,dim);
//5.对结果矩阵进行遍历打印 留意空格和换行符的处理
for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){
        printf("%c",result[i][j]);//打印无& 打印%c
        
        
    }
    printf("\n");
    }
//最后：释放内存
}

```
