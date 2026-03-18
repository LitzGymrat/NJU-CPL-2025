#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//考场遇到80分算法熟悉，100分算法复杂，果断先冲击80分再说
//用上新技巧，转变思维的算法，往往最为清晰简便“第三种解法”
//作业嘛，学点新东西，二维前缀和，我来了。
//周一又去偷看小呆子上信物.....哈哈

//视角的转变，坐标变换：菱形，曼哈顿距离到工整的矩形：使用二位前缀和低复杂度迭代

//！注意题目坐标的要求 和索引的要求！
//题目x,y是第x行第y列！从1，1开始！需要调整！


//如何坐标变换？根据原不等式处理，代数变形得到新的工整不等式
// x+y<=x_0+y_0 +d; x-y<= x_0-y_0 +d
//先采用0索引，后续调整。
// u = x+y;v = x-y  
//0<=u<=R+C-2;
// -C<=v<=R-1;,出现负数，做个偏移：全部+C——        0<=v<=R+C-1

int original_grid[700][700];
//初始化二维数组为0
long long  new_grid[1500][1500] = {0};
//二维前缀和数组
//可能发生累加的数组！定为longlong防止溢出！
long long prefix_sum[1500][1500] = {0};
//可能有多个最佳点位：维护一个数组。函数内部修改数组即可
//编写添加最佳点位和清空最佳点位的函数。
int max_centres[1000][2] = {0};
int max_counts = 0;

void grid_change(int n,int m){
    //进行坐标变换
    for(int i=0;i<n;i++){
        for(int j = 0;j<m;j++){
            int u = i+j;
            int v = i-j+m;
            //全局变量直接调用即可。
            new_grid[u][v] = original_grid[i][j];


        }
    }

}

//写一个二维前缀和计算函数 把整图二维前缀和算出来吧
//注意u，v范围，覆盖全部点
//！前缀和差分：目标区域 = 右下角前缀和 + 左上角前缀和 -右上角前缀和-左上角前缀和
void two_dim_prefix_sum(int n,int m){
    //注意计算前缀和时，虽然从1开始遍历，但是含零的坐标对应前缀和处是有值的！
            //如果直接从0开始，会漏掉！
            //需要特别处理！
            //仅仅这样不够，会漏掉第一行其他
    // prefix_sum[0][0] = new_grid[0][0];
    // prefix_sum[0][1] = new_grid[0][1] + new_grid[0][0];
    // prefix_sum[1][0] = new_grid[1][0] + new_grid[0][0];
    
    
    //从零开始+边界检查
    for(int i=0;i<=n+m-2;i++){
        //复制黏贴调整循环变量
        for(int j=0;j<=n+m-1;j++){
            //两边+两中间 - 1中间 + 一角
            //边界检查
            long long val_up = (i>0) ? prefix_sum[i-1][j] : 0;
            long long val_left = (j>0) ? prefix_sum[i][j-1] : 0;
            long long val_up_left = (j>0 && i>0) ? prefix_sum[i-1][j-1] : 0;
            prefix_sum[i][j] = val_up + val_left - val_up_left + new_grid[i][j];
    }
    }


}


void push_in(int r,int c){
    max_centres[max_counts][0] = r;
    max_centres[max_counts][1] = c;
    max_counts++;
}

void clear(){
    for(int i=0;i<max_counts;i++){
        max_centres[i][0] = -1;
        max_centres[i][1] = -1;
    }
    max_counts = 0;

}



long long int get_max_val(int n,int m,int d){
    //初始化和变量：最小值！
    //足够小的值：-1e18
    long long int max_val = -1e18;
    //每个坐标进行转换遍历
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            int u = i+j;
            int v = i-j+m;
            //计算查询边界
            //检查边界

            //坐标命名意义清晰！避免混淆！u1,u2意义不明！
            // int u1 = (u+d > n+m-2) ? n+m-2 : u+d;
            // int u2 = (u-d < 0) ? 0 : u-d;
            // int v1 = (v+d > n+m-1) ? n+m-1 : v+d;
            // int v2 = (v-d < 0) ? 0 : v-d;
            int u_end = (u+d > n+m-2) ? n+m-2 : u+d;
            int u_start = (u-d < 0) ? 0 : u-d;
            int v_end = (v+d > n+m-1) ? n+m-1 : v+d;
            int v_start = (v-d < 0) ? 0 : v-d;

            //计算区域和
            //!!前缀和的包含性：-1处理,1*1到4*4，直接减的话，会把(1,1)需要的给减没，往后退一位再分别减掉两侧
            //为了处理包含性，我们会减一，但是要担心数组越界！相应部分归0增加检查，安全计算！
            long long S_whole = prefix_sum[u_end][v_end];
            //start 和 end相对应
            long long S_up = (u_start > 0) ? prefix_sum[u_start-1][v_end] : 0;
            long long S_left = (v_start > 0) ? prefix_sum[u_end][v_start-1] : 0;
            long long S_overlap = (v_start > 0 && u_start > 0) ? prefix_sum[u_start-1][v_start-1] : 0;
            long long current_sum = S_whole + S_overlap - S_up - S_left;

            //检查并更新最大值和最大点列表
            if(current_sum > max_val){
                max_val = current_sum;
                //这种：涉及清空函数和添加函数
                clear();
                push_in(i,j);
            }
            else if(current_sum == max_val){
                push_in(i,j);
            }
            
    }
    }
    return max_val;
}



int main(){
    int n,m,d;
    scanf("%d %d %d",&n,&m,&d);
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
        scanf("%d",&original_grid[i][j]);
    }
    }
    grid_change(n,m);
    two_dim_prefix_sum(n,m);
    // get_max_val(n,m,d);不要多余调用！

    //打印。
    //调用一次，把变量储存好。
    long long max_val = get_max_val(n,m,d);
    printf("%lld %d\n",max_val,max_counts);
    for(int i=0;i<max_counts;i++){
        //调整索引。
        //新技术，但是留意，%c使用单引号！
        printf("%d %d\n",max_centres[i][0]+1,max_centres[i][1]+1);
    }
    return 0;
}