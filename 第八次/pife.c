#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//动态分配三个字符串：读入；双缓冲
//0.读入字符串，获取长度
//1.写一个检查函数，不存在生命，存在生命的两种情况；记得边界检查。
//

//编写辅助函数：返回相邻位置的同类和异类数量

//更通用的方式：传入数组，位置，和目标字符！！
//抓住更本质的东西：统计邻居是特定字符的数量：传入数组，索引，目标字符。
int count_neighbors(char* cells,int index,char target,int len){
    int count = 0;
    for(int i=-3;i<=3;i++){
        //检查数组越界:最大有效索引：len - 1
        if(index + i >= 0 && index + i < len && i!=0 ){//去掉自己

            if(*(cells + i + index) == target){
                count ++;
            }
        }

    }
    return count;


}



// int get_same(char* pointer_target_cell,int distance,int len){
//     char c = *pointer_target_cell;
//     int count_of_same = 0;
//     //相邻位置遍历
//     for(int i=-3;i<=3;i++){
//         //检查数组越界
//         if(distance + i >= 0 && distance + i <= len && i!=0 ){

//             if(*(pointer_target_cell + i) == c){
//                 count_of_same ++;
//             }
//         }

//     }
//     return count_of_same;

// }
// int get_diffrent(char* pointer_target_cell,int distance,int len){
//     //传入的是存在细胞的指针
//     char c = (*pointer_target_cell == 'A') ? 'B' : 'A';
//     int count_of_dif = 0;
//     //相邻位置遍历
//     for(int i=-3;i<=3;i++){
//         //检查数组越界
//         //跳过i = 0!!!跳过自己！
//         if(distance + i >= 0 && distance + i <= len && i!=0){
//             if(*(pointer_target_cell + i) == c){
//                 count_of_dif ++;
//             }
//         }

//     }
//     return count_of_dif;

// }

//2.读写分离，双缓冲思想：Old;next,使用strncpy
//传参顺序，还是先old吧
void cells_iterate_1_time(char* cells_old,char* cells_next,int len){
    //一个一个位置遍历
    for(int i=0;i<len;i++){
        //位置不空的情况
        if(*(cells_old + i) == 'A' || *(cells_old + i) == 'B'){
            //相邻位置遍历
            //1.存在竞争物种，消亡
            //2.有5 / 6个相同物种，消亡
            //3.有 0 / 1个相同物种消亡
            char same = *(cells_old + i);
            char dif = (*(cells_old + i) == 'A') ? 'B' : 'A';
            int count_dif = count_neighbors(cells_old,i,dif,len);
            int count_same = count_neighbors(cells_old,i,same,len);
            //
            if(count_dif != 0 || count_same == 0 || count_same == 1 || count_same == 6 || count_same == 5 ){
                //归空
                *(cells_next + i) = '.';
            }
            //活细胞，活下来，if 和 else分支的留神！
            else 
            {   //分支的完整性
                *(cells_next + i) = *(cells_old + i);
            }
            
        }
        else if(*(cells_old + i) == '.'){
                //需要传入的是字符指针！！！不是'A'整型！
                //未初始化的指针：大忌！未定义行为！这样不合理！我们需要字符串相应位置！
                //指针初始化 ：char A = 'A';，用取地址符char* p  = &A
// ❌ 危险
// char *p;
// *p = 'A';  // p指向哪里？

// // ✅ 方法1：指向已有变量
// char c;
// char *p = &c;
// *p = 'A';

// // ✅ 方法2：动态分配
// char *p = malloc(sizeof(char));
// *p = 'A';
// free(p);

// // ✅ 方法3：不需要指针！
// char c = 'A';
                // char * A;
                // char * B;
                // *A = 'A';
                // *B = 'B';
                int num_A = count_neighbors(cells_old,i,'A',len);
                int num_B = count_neighbors(cells_old,i,'B',len);
                //有2到4个A同类
                if((num_A) >= 2 && (num_A) <= 4 && num_B == 0){
                    *(cells_next + i) = 'A';
                }
                //有2到4个B同类
                else if((num_B) >= 2 && (num_B) <= 4 && num_A == 0){
                    *(cells_next + i) = 'B';
                }
                //无同类
                else{
                    //赋值而非判断：单等号
                    *(cells_next + i) = '.';
                }
        }
    }




}







int main(){
    int round;
    scanf("%d",&round);

    char* cells_start = (char*)calloc(1005,sizeof(char));
    char* cells_old = (char*)calloc(1005,sizeof(char));
    char* cells_next = (char*)calloc(1005,sizeof(char));

    
    //读入
    scanf("%s",cells_start);
    int len = strlen(cells_start);
    //转入旧缓冲区
    strncpy(cells_old,cells_start,len);

    //循环

    for(int i = 0;i<round;i++){
        cells_iterate_1_time(cells_old,cells_next,len);
        //迭代一次，调整缓冲区
        
        strncpy(cells_old,cells_next,len);
    }
    //若有0round,输出考虑cells_old!储存了最新状态
    printf("%s\n",cells_next);

    free(cells_start);
    free(cells_old);
    free(cells_next);
    return 0;
}