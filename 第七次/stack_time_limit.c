#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//栈：处理回溯问题！
//经典括号序列！



//0.构建一个栈结构体
//1.建立入栈，出栈，查看栈顶函数
//2.建立字符数组：100010大小
//3.建立一个栈用于判断
//4.读取字符后，遍历字符数组，遇到左括号入栈，遇到右括号查看栈顶，若匹配则出栈
//5.最后检查栈是否为空

typedef struct{
    char brackets_stack[100010];
    int top;
}stack;

//初始化
//指针传递！需要修改外部结构体变量生效！
void stack_init(stack *s){
    //下标默认为-1
    //点：解开实体；箭头：处理指针(*s).top.相当于s->top
    //数组不能用初始化表达式在运行时赋值，只能第一次初始化的时候这样整
    // s->brackets_stack = {0};
    //使用memset清零！

    memset(s->brackets_stack,0,sizeof(s->brackets_stack));
    s->top = -1;
}

//入栈
void stack_push(stack *s,char left_bracket){
    s->top ++;
    s->brackets_stack[s->top] = left_bracket;
}


//出栈
void stack_pop(stack *s){
    s->brackets_stack[s->top] = 0;
    s->top--;
    
}

//查看栈顶
char stack_peek(stack *s){
    return s->brackets_stack[s->top];
}

// char brackets[100010] = {'0'};
//数字0：对应空字符；'0'，并非对应空字符.
//全局数组：
char brackets[100010] = {0};

//全局结构体
//创建结构体本身，传入函数时使用取地址符！
stack s;
//dont repeat yourself 封装函数！
int bracket_check(stack* s,char bracket){
    if(s->top == -1) return 0;
    char target_bracket;
    switch(bracket){
        case(')'):
            target_bracket = '(';
            break;
        case(']'):
            target_bracket = '[';
            break;
        case('}'):
            target_bracket = '{';
            break;
    }
    if(stack_peek(s) == target_bracket){
                stack_pop(s);
            }
    else{
        return 0;
    }
    return 1;
    }


    



//判断函数

int check_valid_brackets(char* brackets,stack *s){
    int i=0;
    //考虑空串：edge case!
    //上来就可以边界检查
    if(s->top == -1) return 1;

    while(brackets[i] != 0){

        if(brackets[i] == '(' || brackets[i] == '['|| brackets[i] == '{'){
            //入栈
            stack_push(s,brackets[i]);
        }
        else{

            if(bracket_check(s,brackets[i]) == 0) return 0;
        }
        
            //不匹配立刻返回false!
            //early return +及时制止
            //防止一些嵌套的复杂状况发生！绕过我们的算法！
            //时间超限，看看是不是循环变量出问题了
            i++;
        }
        // if(brackets[i] != '}' && brackets[i] != '[' && brackets[i] != '{' && brackets[i] != ')' && brackets[i] != ']' && brackets[i] != '(' && brackets[i] != 0){
        //     printf("%c\n",brackets[i]);
        //     return 0;
        // }

        
    

    return (s->top == -1) ? 1 : 0;

}

int main(){

    int n;
    scanf("%d",&n);

    for(int i=0;i<n;i++){
        //每次清零&激活栈
        //使用取地址符传入指针！
        stack_init(&s);
        scanf("%s",brackets);
        
        //使用取地址符传入指针！
        (check_valid_brackets(brackets,&s)) ? puts("True") : puts("False");




    }

    return 0;
}