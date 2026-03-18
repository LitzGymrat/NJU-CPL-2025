#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
//双链表结构体
//节点
typedef struct Node{

    char c;
    // Node* prev;
    // Node* next;
    //内部需要struct Node*
    struct Node* prev;
    struct Node* next;

}Node;

//储存链表信息的结构体
typedef struct linked_list{
    Node* head;
    Node* tail;
    
    int size;
}linked_list;

//1.链表创建函数
linked_list* linked_list_create(){
    //变量名不跟类型名重复！
    linked_list* list = (linked_list*)malloc(sizeof(linked_list));
    //判断内存分配失败与否
    if(!list) exit(1);
    //构建虚拟头尾节点 使用堆动态分配。才能活到函数外面！
    // Node* dummy_head;
    // Node* dummy_tail;
    Node* dummy_head = (Node*)malloc(sizeof(Node));
    if(!dummy_head ) exit(1);
    Node* dummy_tail = (Node*)malloc(sizeof(Node));
    if(!dummy_tail ) exit(1);
    //直接查吧，从尾部开始，不费多少时间。如无必要，勿增实体
    // Node* last_upper = (Node*)malloc(sizeof(Node));
    // if(!last_upper ) exit(1);
    // Node* last_lower = (Node*)malloc(sizeof(Node));
    // if(!last_lower ) exit(1);
    list->head = dummy_head;
    list->tail = dummy_tail;
    dummy_head->prev = NULL;
    dummy_head->next = dummy_tail;
    dummy_tail->prev = dummy_head;
    dummy_tail->next = NULL;
    // list->last_upper = last_upper;
    // list->last_lower = last_lower;
    list->size = 0;
    //指针传递
    return list;
}

//2.链表摧毁函数
void list_destroy(linked_list* list){
    Node* current;
    Node* prev;
    current = list->head;
    while(current != NULL){
        prev = current;
        //赋值后。二者对应的内存相同，不能随意释放！等两者都用完了先
        current = current->next;
        free(prev);
    }
    //释放链表本身
    free(list);
}

//3.链表删除函数
void list_delete(Node* node_to_delete){
    //头尾相接
    Node* next = node_to_delete->next;
    node_to_delete->prev->next = next;
    next->prev = node_to_delete->prev;
    
    free(node_to_delete);
    
}
//4.删除最后一个大/小写字母函数（带更新）

//







void delete_last_alpha(linked_list* list,char a){
    //从尾部开始遍历
    Node* current = list->tail->prev;
    if(a == 'm'){
        //到虚拟头节点即可
        while(current->prev != NULL){
            if(islower(current->c)){
                list_delete(current);
                //删一个就够
                list->size--;
                break;

            }
            current = current->prev;
        }


    }
    else if(a == 'M'){
        while(current->prev != NULL){
            if(isupper(current->c)){
                list_delete(current);
                //删一个就够
                list->size--;
                break;
            }
            current = current->prev;
        }
        //递进放在函数里面。。。。
        // current == current->prev;


    }
}


Node* add_node_last(linked_list* list,char a){
    Node* new_node = (Node*)malloc(sizeof(Node));
    if(!new_node) exit(1);
    //构建临时变量，双向调整
    new_node->c = a;
    Node* prev = list->tail->prev;
    new_node->next = list->tail;
    new_node->prev = prev;
    prev->next = new_node;
    list->tail->prev = new_node;

    list->size++;
    return new_node;
}

void get_last_k(linked_list* list,int k){
    // //找到从哪一个开始：
    // int start  = list->size - k;
    // //从实际结点开始，避免访问虚拟头节点！存在无效数据！
    // Node* current = list->head->next;
    // //数清楚！差一错误！考察两个情况，最后1个，那么要到第二个！从实际头结点开始！
    // for(int i=0;i<start;i++){
    //     current = current->next;

    // }
    // //找到力！嘎嘎输出
    // //注意是到虚拟尾部节点：下一个是NULL




    //双向链表：从尾部往前走到那里，然后再开始！
    //发挥优势！考察尾部就从尾部开始遍历，关键是用好双向链表
    Node* current = list->tail->prev;
    for(int i=0;i<k-1;i++){
        current = current ->prev;
    }
    while(current->next != NULL){
        printf("%c",current->c);
        current = current->next;
    }
    printf("\n");
}



//辅助函数系列
//1.链表创建函数
//2.链表摧毁函数
//3.链表删除函数（只负责删除
//4.删除最后一个大/小写字母函数
//5.末尾增加链表的函数。

//维护：最后一个大/小写字母对应链表

//1.链表创建函数
int main(){
    int n;
    linked_list* list = linked_list_create();
    char* str = (char*)calloc(2000000,sizeof(char));
    char first_c;
    int k;
    scanf("%d",&n);


    //处理“最近一个”，“回退问题” 需要栈上场了。链表：查找慢，修改快
    //想清楚操作的类型，预判时间复杂度，选择数据结构。
    //后进后出：双栈 + 链表（解决顺序问题）
    //指针数组：两个星号
    Node** uppers = (Node**)calloc(2000000,sizeof(Node*));
    int upper_top = 0;//栈顶索引
    Node** lowers = (Node**)calloc(2000000,sizeof(Node*));
    int lower_top = 0;












    for(int i=0;i<n;i++){
        //读单个字符留意：加空格跳过换行符
        scanf(" %c",&first_c);
        
        if(first_c == '?'){
            scanf("%d",&k);
            get_last_k(list,k);
            continue;
        }
        else{
            scanf("%s",str+1);
            str[0] = first_c;
            //注意变量名!外层i循环，内层调整
            int j=0;
            while(str[j] != '\0'){
                if(str[j] != 'm' && str[j] != 'M'){
                    
                    if(isupper(str[j])){
                        uppers[upper_top] = add_node_last(list,str[j]);
                        //这里是有效值下一个栈位
                        upper_top++;
                    }
                    else{
                        lowers[lower_top] = add_node_last(list,str[j]);
                        lower_top++;

                    }
                    


                }
                else{
                    if(str[j] == 'm'){
                        if(lower_top > 0){
                            lower_top--;
                                list_delete(lowers[lower_top]);
        //更新参数
                                list->size--;
    
    
    }
                    }
                    else if(str[j] == 'M'){
                        if(upper_top > 0){
                            upper_top--;
                                list_delete(uppers[upper_top]);
        //更新参数
                                list->size--;
    
    
    }
                    }
                    
                }

                j++;
            }
        }




    }


    //内存释放，检查
    free(str);  
    free(lowers);
    free(uppers);
    list_destroy(list);
    return 0;
}