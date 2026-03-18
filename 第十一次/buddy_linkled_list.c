#include <stdio.h>
#include <stdlib.h>

#define MAXN 10005
//数组模拟链表：逻辑更简单清晰；不易出错
//索引代替指针
int R[MAXN];
int L[MAXN];
//初始化为0
int id[MAXN] = {0};
int power[MAXN];
int idx;
//全局初始化
int head = 0;
int tail = 1;
//全局只能声明和初始化！不能有可执行语句！
//可执行语句在函数中处理
//R[head] = 1

//1.初始化函数：根据给定的内存大小初始化静态数组模拟链表
void init(int n){
    //从2开始分配
    idx = 2;
    R[head] = tail;
    L[tail] = head;
    
    int first_node = idx++;

    R[head] = first_node;
    L[tail] = first_node;
    
    //first_node的左右也需要初始化！
    R[first_node] = tail;
    L[first_node] = head;
    power[first_node] = n;


}

//2.查询函数：遍历节点总数 + 打印id
void query(){
    int current = R[head];
    int count = 0;
    while(current != tail){
        count++;
        current = R[current];
    }

    printf("%d\n",count);
    //printf不需要取地址符
    //重置current
    current = R[head];
    while(current != tail){
        printf("%d",id[current]);
        if(R[current] != tail) printf(" ");
        current = R[current];
    }
    //最后加上换行符
    printf("\n");



}

//3.分裂函数

void split_node(int node){
    //第一步：调整Power值，构建新节点
    //第二步：中间插入新节点
    int new_node = idx++;
    power[node]--;
    power[new_node] = power[node];

    L[new_node] = node;
    R[new_node] = R[node];
    int next = R[node];
    //初始化新node
    id[new_node] = 0;
    L[next] = new_node;
    R[node] = new_node;



}

//4.给定id，内存分配函数
//传入参数，注意不要和全局变量名重复！
void memory_allocate(long long int nid,long long int size){
    //找到最小的可覆盖size的内存大小
    //long long 防止溢出
    long long target = 1;
    int target_power = 0;
    //这里target是具体2的次幂的值，但是我们储存的是指数！
    while(target < size){
        target <<= 1;
        target_power++;
    }

    //while(1)循环，题目保证有解
    //第一次查找恰好符合要求：内存对应，id为空
    //第二次查找最小可分裂者。
    while(1){
        int current = R[head];
        while(current != tail){
            if(id[current] == 0 && power[current] == target_power){
                id[current] = nid;
                //直接return 退出
                return;
            }
            //前进！
            current = R[current];

        }
        //重置，未找到契合者，进行分裂尝试
        current = R[head];
        
        //遍历：从最靠前的往后遍历
        while(current != tail){
            if(id[current] == 0 && power[current] > target_power){
                split_node(current);
                //分裂一次
                //进入下一次大循环
                break;
            }
            //current前进！无限循环留神
            current = R[current];

        }






    }

}


int main(){
    int quests,n;
    scanf("%d %d",&n,&quests);
    //初始化！
    init(n);
    char operation;
    long long nid,memory;
    for(int i=0;i<quests;i++){
        //先读取第一个
        scanf(" %c",&operation);
        if(operation == 'Q'){
            query();
        }
        else{
            scanf("%lld %lld",&nid,&memory);
            memory_allocate(nid,memory);
        }


    }
    return 0;

}