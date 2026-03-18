#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAXN 2000010//宏定义不需要分号：傻瓜替换，预处理内容。
//静态数组模拟链表。
//谁言链表一定要用指针？
//数据量，请求量大时，免去大量malloc，碎片化内存开销。
//用索引下标代表链表
int R[MAXN];
int L[MAXN];
char val[MAXN];
int upper[MAXN],upper_top = 0;
int lower[MAXN],lower_top = 0;
//处理栈顶
//索引代表添加到的指针索引
int idx;


int size;

//1.链表初始化，返回索引
void init(){
    //head是0，tail是1
    int head = 0;
    int tail = 1;
    R[head] = tail;
    L[tail] = head;
    size = 0;

    //预留0，1为虚拟头尾节点，从下标2开始分配
    idx = 2;

    
}

//2.末尾添加:返回新节点的下标，用于存进大/小写字母的栈中
int add_node(char c){
    //先分配，然后idx自增，idx是下一个可用的节点处
    int new_node = idx++;

    val[new_node] = c;
    int prev = L[1];
    R[new_node] = 1;
    L[new_node] = prev;

    R[prev] = new_node;
    L[1] = new_node;

    size++;



    return new_node;



}




//3.删除指定链表

void delete_node(int node){

    int prev = L[node];
    int next = R[node];
    R[prev] = next;
    
    L[next] = prev;
    // idx--;idx不动：只管内存分配到哪里，避免混乱
    size--;

}

//4.打印最后k个

void print_last_k(int k){

    //先找到起点
    // int start = idx - (k-1);

    // for(int i=0;i<k;i++){
    //     //putchar快于printf
    //     putchar(val[start+i]);
    // }
    //索引不保证是相邻的！idx表示一直增的量！只管发牌
    //需要按照R,L数组的关系去找

    int cur = L[1];
    //遍历到开始处
    for(int i=0;i<k-1;i++){
        cur = L[cur];
        
    }
    //打印
    for(int i=0;i<k;i++){
        putchar(val[cur]);
        cur = R[cur];
    }

    printf("\n");



}



int main(){
    int n;
    scanf("%d",&n);
    char* str = (char*)calloc(2000000,sizeof(char));
    //先完整读入，然后根据第一个字符判断
    //?和数字是隔开的！
    int k;

    //先初始化!
    init();
    for(int i=0;i<n;i++){
        scanf("%s",str);
        if(str[0] == '?'){
            scanf("%d",&k);
            print_last_k(k);

        }
        else{
            int j=0;
            while(str[j] != '\0'){
                //放在最后自增，防止越界
                char c = str[j];
                if(c != 'm' && c != 'M'){
                    int new_idx = add_node(c);
                    if(isupper(c)){
                        upper[upper_top++]  = new_idx;
                    }
                    else{
                        lower[lower_top++]  = new_idx;
                    }

                }
                else if(c == 'm' && lower_top > 0){
                    //复制黏贴留神
                    delete_node(lower[--lower_top]);
                    
                    
                }
                else if(c == 'M' && upper_top > 0){
                    
                    delete_node(upper[--upper_top]);
                    
                    
                }
                j++;
            }
        }





    }





    return 0;
}