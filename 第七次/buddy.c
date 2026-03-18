#include <stdio.h>
#include <stdlib.h>

//0.题目核心分析：管理空间链条，管理空间节点。
//特点是什么？有序性，动态性，信息性
//并非管理每个字节，而是每个节点！
//结构体数组，启动！
//使用全局数组变量：堆上开个内存。估计一下大小:10000次操作，开个30000差不多？

typedef struct memory_node{
    //操作涉及2的高幂次，采用Longlong防溢出
    //准确地说：根据内存分配的原理，应该是记录“起始地址”
    long long start_address;
    //大小：size
    long long size;
    int id;
}memory_node;
        
            //模拟链表
memory_node memory_chain[30000];

int node_count = 1;

//1.数据结构化：储存节点信息的结构体：地址，内存大小，id。定义空闲状态：id为0
//2.维护一个查询变量：节点数量
//3.Q查询操作函数：按照节点数量按照地址顺序遍历输出id
//全局变量不用传参！
void node_query(memory_node chain[]){
    //留意题干要求：先输出节点总数
    printf("%d\n",node_count);
    for(int i=0;i<node_count;i++){
                                        //新的换行符和空格打印技术，哈哈
        printf("%d%c",chain[i].id,(i == node_count - 1) ? '\n' : ' ');


    }
}


//初始化第一个数组的函数整一整？
void nodes_init(memory_node chain[],int n){
    chain[0].id = 0;
    chain[0].start_address = 0;
    //使用位运算方便除以 /乘以二的次幂
    //使用LL后缀：将数据提升到long long运算，防止在计算过程中溢出。
    chain[0].size = 1LL << n;


}



//4.内存分配函数
// 0.第一个节点
// 1.计算相应的二的幂次所需内存
// 使用while(1)循环
// 2.从头开始遍历查找，看有无所需内存，若有则跳出 使用标志变量标示
// 3.没有所需内存，从头开始查找到大于所需内存的第一个空节点，更新节点
// 4.储存原来的节点信息：地址，内存大小
// 5.进行数组的搬移，从那个结点开始，从后往前搬移，防止覆盖(复杂度O(n))，尽显数组劣势
// 6.更新节点数量，更新节点

//全局变量不用传参！直接用就可以啦否则会变成值传递只修改副本，很容易导致越界！
void memo_allocation(int id,long long size,memory_node chain[]){
    // 1.计算相应的二的幂次所需内存
    long long required_size = 1;
    while(required_size < size){
        required_size *= 2;
    }
    // 使用while(1)循环:多情况循环遍历迭代：可能A情况符合要求，第一次在B情况，调整后符合A情况！多次遍历才能出去
   
    int success = 0;
    while(1){
     // 2.从头开始遍历查找，看有无所需内存，若有则跳出 使用标志变量标示
        for(int i = 0;i<node_count;i++){
            if(chain[i].size == required_size && chain[i].id == 0){
                success = 1;
                //更新节点
                chain[i].id = id;
                // node_count++; 节点未增加！
                //跳出循环
                break;
            }
        }
        

        if(success) break;//如果已经找到，直接跳出力。
        
        // 3.没有所需内存，从头开始查找到大于所需内存的第一个空节点，更新节点
        int find_success = 0;
        for(int i = 0;i<node_count;i++){
            if(chain[i].size > required_size && chain[i].id == 0){
                find_success = 1;
                //做个命名：增强可读性
                int split_index = i;
                //进行分裂操作！相当于数组扩容！
                //先把原来的记录下来
                long long original_size = chain[i].size;
                long long original_start_address = chain[i].start_address;
                //再从后往前移位
                for(int j = node_count;j>split_index+1;j--){
                    chain[j] = chain[j-1];
                    //前面的分裂，但是占的内存不变，后面的地址也不变
                    //就是那个分裂出来的需要调整一下
                    //!理解内存的方式！
                }
                //此时被分裂者的后面多出一个位置。
                //最后进行分裂，更新两个分裂后的节点数据，和数量
                //分裂出的新节点为空的捏

                //位运算不是直接用就可以，需要赋值！！！
                // chain[split_index].size >> 1;
                chain[split_index].size /= 2;
                chain[split_index+1].size = chain[split_index].size;
                //但是留意题目要求！分裂一次不一定成功，要求恰好匹配，所以要在while(1)中再次循环！
                //内存分配追求优化的结果？
                chain[split_index+1].id = 0;
                chain[split_index+1].start_address = original_start_address + chain[split_index].size;
                node_count++;
                break;
            }
            if(find_success == 1) break;
        }
        


    }
}

//主函数
int main(){
    int n,q;
    scanf("%d %d",&n,&q);
    nodes_init(memory_chain,n);
    //构建一个操作符变量
    char op_type;
    for(int i=0;i<q;i++){
        //读字符时的空格吃换行符
        scanf(" %c",&op_type);
        if(op_type == 'Q'){
            node_query(memory_chain);
        }
        else if(op_type == 'A'){
            int id;
            long long size;//长整型留意
            scanf("%d %lld",&id,&size);
            memo_allocation(id,size,memory_chain);

        }



    }


    
    return 0;
}