# tictactoe.c

**文件路径**: `C:\C_language\nju_oj\23年机试\tictactoe.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <math.h>
//查找的辅助函数封装
int success_search_c(int map[][10],int n,int x,int r,int c){
    int count = 1;
    for(int j=1;j<n;j++){
        
        if(c-j >= 0){
            if(map[r][c-j] == 1) count++;
            if(map[r][c-j] != 1) break;

        }
        


    }

    for(int j=1;j<n;j++){
        if(c+j < n){
            if(map[r][c+j] == 1) count++;
            if(map[r][c+j] != 1) break;

        }
        
        


    }
    return (count >= x) ? 1 : 0;


}

int success_search_r(int map[][10],int n,int x,int r,int c){
    
    int count = 1;
    for(int i=1;i<n;i++){
        
        if(r-i >= 0){
            if(map[r-i][c] == 1) count++;
            if(map[r-i][c] != 1) break;

        }

       
    }
    for(int i=1;i<n;i++){
        if(r+i < n){
            if(map[r+i][c] == 1) count++;
            if(map[r+i][c] != 1) break;

        }
        

        
    }
    
    return (count >= x) ? 1 : 0;


}
//两条对角线
int success_search_diagonal_1(int map[][10],int n,int x,int r,int c){
    int count = 1;
   
    for(int i=1;i<n;i++){
        
        if(r-i >= 0 && c-i>=0){
            if(map[r-i][c-i] == 1) count++;
            if(map[r-i][c-i] != 1) break;

        }

       
    }
    for(int i=1;i<n;i++){
        if(r+i < n && c+i < n){
            if(map[r+i][c+i] == 1) count++;
            if(map[r+i][c+i] != 1) break;

        }
        

        
    }
    
    return (count >= x) ? 1 : 0;


}
int success_search_diagonal_2(int map[][10],int n,int x,int r,int c){
    int count = 1;
   
    for(int i=1;i<n;i++){
        
        if(r-i >= 0 && c+i < n){
            if(map[r-i][c+i] == 1) count++;
            if(map[r-i][c+i] != 1) break;

        }
        
        
    }
    for(int i=1;i<n;i++){
        if(r+i < n && c-i >= 0){
            if(map[r+i][c-i] == 1) count++;
            if(map[r+i][c-i] != 1) break;

        }
        

        
    }
    
    
    return (count >= x) ? 1 : 0;


}



//全部化归到1的情况！
int success_check(int map[][10],int n,int x){
    int success = 0;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(map[i][j]==1){
                
                if(success_search_diagonal_1(map,n,x,i,j) || success_search_c(map,n,x,i,j) || success_search_r(map,n,x,i,j) || success_search_diagonal_2(map,n,x,i,j)){
                    
                                   
                    success = 1;
                    return success;
                }

            }
        
    }

    }
    return success;


}
//包含化归的整体核心函数

int three_pigs_check(int map[][10],int n,int x){
    int count = 0;
    int draw = 1;
    int win;
    for(int k = 0;k<3;k++){
        //对于整个地图进行化归
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(k>0) map[i][j] /= 2;
        
    }                   

    }
    
    
    if(success_check(map,n,x)){
        count++;
        win = 1 << k;
        
    }
   }
   if(count != 1) puts("draw");
   else if(count == 1) printf("%d\n",win);



}
int main(){
    int t,x;
    scanf("%d %d",&t,&x);
    for(int q=0;q<t;q++){
        int n;
        scanf("%d",&n);
        int map[10][10] = {0};
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                scanf("%d",&map[i][j]);
            
        }
        }
        three_pigs_check(map,n,x);





    }

    return 0;

}
```
