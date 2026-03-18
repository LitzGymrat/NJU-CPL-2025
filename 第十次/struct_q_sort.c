#include <stdio.h>
#include <stdlib.h>
//排序的是：结构体数组
//传入：结构体指针，所以三种结构体内部数值比较规则
//需要编写三种对于两个结构体的比较规则
//结构体先定义。。。需要传入函数。。
typedef struct{
    //初始化字符指针？还是数组？这里还是用数组吧。。。方便一点，不然还要初始化
    //否则会出现空指针。。。
    char name[21];
    int total_attack_score;
    int total_defence_score;
    int total_tactical_score;

}team_data;
//qsort要求比较函数是const void*的传入。
// int compare_attack(team_data* t1,team_data* t2){
//     //降序排序：调换正负值
//     //qsort默认升序
//     if(t1->average_attack_score > t2->average_attack_score) return -1;
//     else if(t2->average_attack_score > t1->average_attack_score) return 1;


//     return 0;
// }

// int compare_defence(team_data* t1,team_data* t2){
//     //降序排序：调换正负值
//     //qsort默认升序
//     if(t1->average_defence_score > t2->average_defence_score) return -1;
//     else if(t2->average_defence_score > t1->average_defence_score) return 1;

    
//     return 0;
// }

// int compare_tactical(team_data* t1,team_data* t2){
//     //降序排序：调换正负值
//     //qsort默认升序
//     if(t1->average_tactical_score > t2->average_tactical_score) return -1;
//     else if(t2->average_tactical_score > t1->average_tactical_score) return 1;

    
//     return 0;
// }



int compare_attack(const void* a,const void* b){

    //指针类型转换。(+解引用)
    team_data* t1 = (team_data*) a;
    team_data* t2 = (team_data*) b;

    //降序排序：调换正负值
    //qsort默认升序
    if(t1->total_attack_score > t2->total_attack_score) return -1;
    else if(t2->total_attack_score > t1->total_attack_score) return 1;


    return 0;
}

int compare_defence(const void* a,const void* b){
    team_data* t1 = (team_data*) a;
    team_data* t2 = (team_data*) b;
    //降序排序：调换正负值
    //qsort默认升序
    if(t1->total_defence_score > t2->total_defence_score) return -1;
    else if(t2->total_defence_score > t1->total_defence_score) return 1;

    
    return 0;
}

int compare_tactical(const void* a,const void* b){
    team_data* t1 = (team_data*) a;
    team_data* t2 = (team_data*) b;
    //降序排序：调换正负值
    //qsort默认升序
    if(t1->total_tactical_score > t2->total_tactical_score) return -1;
    else if(t2->total_tactical_score > t1->total_tactical_score) return 1;

    
    return 0;
}

//1.多样数据：构建球队数据结构体：球队名，
//三个平均：平均进攻评分，平均防守评分和平均战术组织评分

//2.主函数
    //1.根据输入构建结构体数组（球队数量），动态分配
//遍历读取，双重循环，维护三个平均值变量进行计算。储存进结构体。

    //2.先编写比较函数，然后三个qsort排序，完了进行输出
int main(){
    int num_team;
    //长度不超过20：开21，需要留空间给'\0'
    char name_player[21];
    scanf("%d",&num_team);
    //动态分配，建立结构体数组
    
    team_data* teams = (team_data*)malloc(num_team * sizeof(team_data));



    //双重循环读取 + 计算
    for(int i=0;i<num_team;i++){
        //先读取队名
        scanf("%s",teams[i].name);

        //初始化！！！！！
        //整数除法！涉及平均值这种计算，请用float!
        // float average_attack_score = 0,average_defence_score = 0,average_tactical_score = 0;
        // float attack_score = 0,defence_score = 0,tactical_score = 0;
        //直接用total好了。。。浮点数比较，可能存在精度问题，这里反正总和即可
        // int total_attack_score = 0,total_defence_score = 0,total_tactical_score = 0;
        int attack_score = 0,defence_score = 0,tactical_score = 0;
        //初始化！
            teams[i].total_attack_score = 0;
            teams[i].total_defence_score = 0;
            teams[i].total_tactical_score = 0;
        for(int j=0;j<11;j++){
            //读取占位符的调整！
            //OJ说明整数：用整数占位符读取，后续调整
            scanf("%s %d %d %d",name_player,&attack_score,&defence_score,&tactical_score);

            
            
            teams[i].total_attack_score += attack_score;
            teams[i].total_defence_score += defence_score;
            teams[i].total_tactical_score += tactical_score;
            
        }
        //整数除法问题！！！！！！！！！！！！！！！！！
        //.0保证浮点除法
        // teams[i].average_attack_score = average_attack_score / 11.0;
        // teams[i].average_defence_score = average_defence_score / 11.0;
        // teams[i].average_tactical_score = average_tactical_score / 11.0;
        //学会调试。。。
        // printf("%d %d %d\n",teams[i].average_attack_score,teams[i].average_defence_score,teams[i].average_tactical_score);

    }
    //平均进攻评分降序
    qsort(teams,num_team,sizeof(team_data),compare_attack);
    for(int i=0;i<num_team;i++){
        //加空格
        printf("%s",teams[i].name);
        if(i != num_team-1) printf(" ");

    }
    printf("\n");
    //平均防守评分降序
    qsort(teams,num_team,sizeof(team_data),compare_defence);
    for(int i=0;i<num_team;i++){
        printf("%s",teams[i].name);
        if(i != num_team-1) printf(" ");

    }
    printf("\n");
    //平均战术评分降序
    qsort(teams,num_team,sizeof(team_data),compare_tactical);
    for(int i=0;i<num_team;i++){
        printf("%s",teams[i].name);
        if(i != num_team-1) printf(" ");

    }
    printf("\n");
    //释放内存
    free(teams);
    return 0;
}