# match.c

**文件路径**: `C:\C_language\nju_oj\第五次\match.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

// 输入；
// “对于每个图案对应的方块”；
// 需要按编号从小到大考虑每一对方块；
// “每次从整个地图中寻找” 在逻辑上是正确的，但太低效了。是否可以（提前）只遍历一次地图就记录下每个编号对应的两个方块在哪里？如何实现？
// “考虑它们的某个方向上是否没有其他方块阻碍”；
// 一共需要考虑四个方向。
// 在检查这些方向时，哪些操作是相同的，哪些部分是不同的？试着把相同的部分提炼出来。
// “如果是则消除”；
// 消除后是否还需要更新数据？
// 输出。


//本地防止爆栈数组开小，回去记得调整。

typedef struct Point{
        int r;
        int c;
    }Point;

    //需要两个坐标同时满足条件，构建辅助检查函数方便处理
int check_up(int map[][10],int n,int m,int r,int c,int k){
    
    for(int q=1;q<=r;q++){
            if(map[r-q][c] != 0) return 0;
        }
    return 1;
}

int check_down(int map[][10],int n,int m,int r,int c,int k){
    
     //检查下方向
        for(int q=1;q<= n-1-r;q++){
             if(map[r+q][c] != 0) return 0;
        }
    return 1;
}

int check_left(int map[][10],int n,int m,int r,int c,int k){
    
    //检查左方向
        for(int q=1;q<= c;q++){
             if(map[r][c-q] != 0) return 0;
        }
    return 1;
}

int check_right(int map[][10],int n,int m,int r,int c,int k){
    
    //检查右方向
        for(int q=1;q<= m-1-c;q++){
             if(map[r][c+q] != 0) return 0;
        }
        return 1;
}


    //编写检查函数
int check(int map[][10],int n,int m,Point position[][2],int k){
    
        int r1 = position[k][0].r;
        int c1 = position[k][0].c;
        int r2 = position[k][1].r;
        int c2 = position[k][1].c;
    //同时成立
        if(check_up(map,n,m,r1,c1,k) && check_up(map,n,m,r2,c2,k)) return 1;
        if(check_down(map,n,m,r1,c1,k) && check_down(map,n,m,r2,c2,k)) return 1;
        if(check_left(map,n,m,r1,c1,k) && check_left(map,n,m,r2,c2,k)) return 1;
        if(check_right(map,n,m,r1,c1,k) && check_right(map,n,m,r2,c2,k)) return 1;

        return 0;

        
}

void match(int map[][10],int n,int m){
    //传入map
    //1.创建一个储存每种编号位置的数组[k][2]（二维数组：一个维度表示一个性质，一个表示第几次出现，一个表示编号），创建一个计数数组：数据结构化
    //2.遍历，读取每种编号位置，计数，出现的是第一次/第二次
    //3.创建一个检查函数；创建4个检查函数，dont repeat yourself,提炼相同部分
    //4.成功检查返回1，把相应编号储存到结果数组
    //5.状态更新：将消除的位置改为0.

    

    //创建位置储存者:结构体数组
    Point position[50][2];
    //初始化
    for(int i=0;i<50;i++){//长度为50，循环到i<50
        for(int j=0;j<2;j++){//j++而非i++!
            position[i][j].r = 0;
            position[i][j].c = 0;
    }
    }
    
    int count[50] = {0};//初始化数组的简洁方式：花括号赋值第一个元素为0
    //创建计数数组，只遍历一次就记下全部位置
    for(int i=0;i<n;i++){//长度为n，遍历到<n
        for(int j=0;j<m;j++){
            int k = map[i][j];//获取编号
            int c = count[k];//获取第几个（计数数组大显神威
            position[k][c].r = i;
            position[k][c].c = j;
            count[k]++;
        }
    }



    for(int k=1;k<=n*m/2;k++){
       
        if(check(map,n,m,position,k)) {
            printf("%d",k);
            //职责分离：在check函数外更新状态,check就专注于Check
            Point p1 = position[k][0];
            Point p2 = position[k][1];//先得到相应结构体再获取内部数值：更简洁明了，比起直接获取结构体内部值
            map[p1.r][p1.c] = 0;
            map[p2.r][p2.c] = 0;
            if(k!=n*m/2 + 1) printf(" ");//空格是有条件输出！消除了才输出！
                }
                
        
    }
    //最后的换行符
    printf("\n");

}
int main(){
    int n,m;
    scanf("%d %d",&n,&m);
    int map[10][10];
    
    //初始化
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){//j++!
            map[i][j] = 0;
            
    }
    }
    //读取
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            scanf("%d",&map[i][j]);
            
    }
    }
    //调用函数
    match(map,n,m);
    return 0;
}


```
