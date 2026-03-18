# 2D_array_loop.c

**文件路径**: `C:\C_language\nju_oj\第五次\2D_array_loop.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <string.h>//string头文件包含memset
int sudoku_check(int sudoku[9][9]){
    int check = 1;
    //使用计数数组检查重复出现
    int count[10];
    memset(count,0,sizeof(count));
    //此时数组未退化，可以用sizeof(数组）读整块内存
    //1.检查一行
    for(int i=0;i<9;i++){
        //在每行检查之前清零
        memset(count,0,sizeof(count));
        for(int j=0;j<9;j++){
        count[sudoku[i][j]]++;
        if(count[sudoku[i][j]] > 1){
            check = 0;
            return check;
        }
        
    }
    
    }
    //2.检查一列
    for(int i=0;i<9;i++){
        //在每行之前进行清零
        memset(count,0,sizeof(count));
        for(int j=0;j<9;j++){
        count[sudoku[j][i]]++;
        if(count[sudoku[j][i]] > 1){
            check = 0;
            return check;
        }
        
    }
    
    }
    //3.检查每个九宫格
    for(int k=0;k<=6;k+=3){
        for(int q=0;q<=6;q+=3){
            memset(count,0,sizeof(count));
            for(int i=0;i<3;i++){
                 for(int j=0;j<3;j++){
                    count[sudoku[i+k][j+q]]++;
                        if(count[sudoku[i+k][j+q]] > 1){//统一行列的命名方式：清晰
                            check = 0;
                            return check;
        }
        
    }
    
    }
        
    }
    }

    return check;
}

int main(){
    int sudoku[9][9];
    int check = 1;
    //1.读取数独
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
        scanf("%d",&sudoku[i][j]);
    }
    
    }
    //2.进行运算
    check = sudoku_check(sudoku);
    (check) ? printf("YES\n") : printf("NO\n");
    
}
```
