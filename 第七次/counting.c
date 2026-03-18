#include <stdio.h>

//1.构建一个判定正方形数量的函数 传入行列，grid
// 0.维护一个数量变量
// 1.每一行，每一列遍历查找相邻的"/,\\"
// 2.找到之后，计算边长的范围再遍历不同的边长，定位需要检查的网格
// 3.进行遍历检查，留意边界，退出，更新数量变量



//构建一个细节的检查函数

int square_check(int diagonal,char grid[][100],int c_first, int r_first,int c,int r){
    
    //检查的算法：思考怎么处理？上下对应！
    
    for(int i=0;i<diagonal;i++){
        //左侧的检查
        //两边的行是相同的！
        int new_c_left = c_first - i;
        int new_r = r_first + i;
        //下方！注意跳的格数！
        int down_r = new_r + (2*diagonal - 1 - 2*i );
        //边界检查
        if(new_c_left < 0 || new_r >= r || down_r >= r){
            return 0;
            
        }
        if(grid[new_r][new_c_left] != '/' || grid[down_r][new_c_left] != '\\'){
            return 0;
            
        }
        //右侧的检查
        //加个1
        int new_c_right = c_first + i + 1;
        
        
        //边界检查
        if(new_c_right >= c || new_r >= r || down_r >= r){
            return 0;
            
        }
        if(grid[new_r][new_c_right] != '\\' || grid[down_r][new_c_right] != '/'){
            return 0;
            
        }

    }
    //中途调试！
    printf("%d %d\n",r_first,c_first);
    return 1;

}

    //习惯先r后c
int count_square(int r,int c,char grid[][100]){
    int count = 0;
    //最大边长
    int l_m = (c >= r) ? c : r;
    //最长对角线的一半
    //不是这样按照2的幂次算啊！
    // int half_max_diagonal = 1;
    // while(half_max_diagonal * 2 < l_m){
    //     half_max_diagonal *= 2;
    // }
    //最大可能半对角线长度
    int half_max_diagonal = l_m / 2;
    //直接除以2，若为奇数，小数会被int运算取整
    for(int i=0;i<r-1;i++){
        for(int j=0;j<c-1;j++){
            int check  = 1;
            if(grid[i][j] == '/' && grid[i][j+1] == '\\'){
                //进入判断
                for(int k=1;k <= half_max_diagonal;k++){ 
                    //注意每个点边长都要判断！
                    if(square_check(k,grid,j,i,c,r) == 1){
                        count++;
                        //并非一个边长完成就跳出，继续！
                        
                    }
                    //不断循环！
                    
                    //没有跳出，检查通过，增加

                }
            }
            
        
    }
    }

    return count;



}

int main(){
    int r,c;
    char grid[100][100] = {0};
    scanf("%d %d",&r,&c);
    //读取
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            //读取字符的格外处置
            scanf(" %c",&grid[i][j]);
        
    }
    }
    


    int count;
    count = count_square(r,c,grid);
    printf("%d\n",count);

    return 0;
}