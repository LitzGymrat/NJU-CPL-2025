#include <stdio.h>
#include <stdlib.h>


#define MAXN 100005
//1.数组模拟链表
//结构体数组：储存字符串 & 下个索引
//单向链表即可
//索引表示链表

typedef struct{
    char str[25];
    int next;

}Node;

Node Nodes[MAXN];

int main(){
    int n;
    scanf("%d",&n);
    int d;
    //题目是1-index，做调整
    //视零为终点，读取的整数要做检查！
    for(int i=1;i<=n;i++){
        //取地址符。。。
        scanf("%s %d",Nodes[i].str,&d);
        Nodes[i].next = ( d >= 1 && d <= n) ? d : 0;


    }
    //开干！
    //从1索引开始 + 一个指示变量，方便下面条件判断
    int slow = 1,fast = 1,is_cycle = 0;
    while(fast != 0 && Nodes[fast].next != 0){
        slow = Nodes[slow].next;
        fast = Nodes[Nodes[fast].next].next;

        if(slow == fast){
            is_cycle = 1;
            break;
        }



    }

    if(is_cycle == 0){
        puts("-1");
    }
    else{
        slow = 1;
        //fast留在相遇点，两个变成一步走
        while(slow != fast){
            slow = Nodes[slow].next;
            fast = Nodes[fast].next;
        }
        //理论计算，二者会在入口相遇
        printf("%s\n",Nodes[slow].str);
    }


    return 0;
}

//2.龟兔赛跑算法
//处理环判断问题
//while循环（添加后面是否有位置的检查
//slow走一步，fast走两步
//is_cycle的判断
//是否出现二者相等
//相等，把慢的放置回去，各自每次走一步
//知道二者相等
//然后输出
