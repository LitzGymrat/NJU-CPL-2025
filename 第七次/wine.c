#include <stdio.h>
#include <stdlib.h>


//1.计数排序价值
//2.维护一个容量常量
//3.维护一个动态酒量，动态价值
//4.在计数排序的基础上遍历添加
//5.判断是否满，如果满的话做相应的处理



int get_max_val_wine(int count_wine[][2],int l){
    //初始酒量
    int ml = 0;
    //初始价值
    int val = 0;
    //价值从大到小遍历！i代表价值
    for(int i = 49999;i>0;i--){
        if(count_wine[i][0] != 0){
            //未超价值
            //小的情况居多，放前面，减少判断量
            if(ml + count_wine[i][1] < l){
                //i代表每毫升价值！需要相乘
                val += i * count_wine[i][1];
                ml += count_wine[i][1];

            }
            else if(ml + count_wine[i][1] >= l){
                //满溢补齐处理
                val += i * (l-ml);
                ml = l;
                break;
            }
        }
    }
    return val;

    
}
//oj可能会出现很大的数！计数数组要开够大，如果数组越界，未定义行为会导致运行错误！
int count_wine[50000][2] = {0};

int main(){
    int n,l;
    scanf("%d %d",&n,&l);
    
    int* wine_val = (int*)calloc(10000,sizeof(int));
    int* wine_ml = (int*)calloc(10000,sizeof(int));
    //释放内存
    for(int i=0;i<n;i++){
        scanf("%d",&wine_val[i]);
        //计数每个价值的酒，顺便排序
        count_wine[wine_val[i]][0]++;
    }
    // 一次遍历完成排序
    // 自动将相同价值的酒聚合
    // 避免了复杂的排序算法
    
    
    for(int i=0;i<n;i++){
        scanf("%d",&wine_ml[i]);
        //每个价值的酒对应的毫升数！

        //二维数组储存两个信息！ 一种酒对应一个Ml:二维计数数组发力！
        count_wine[wine_val[i]][1] += wine_ml[i];
    }
    
    int max_val = get_max_val_wine(count_wine,l);
    printf("%d\n",max_val);
    free(wine_ml);
    free(wine_val);
    return 0;

}