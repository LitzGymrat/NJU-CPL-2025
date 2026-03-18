#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//1.硬性规则：字母作为参数：可以预处理，字母作为索引，读取规则：查表
//2.数据结构化：分离解析和输出：参数 /  是否有值 / 输出值
//3.结构体数组：储存结果。
//具体判断：if-else分支/
//用于映射规则的数组:0 , 1 ,2：代表参数无效；参数有效无值；有效有值

int rule_map[256] = {0};
//复杂规则：数据结构化。
typedef struct Result{
    char opt_name;
    char arg_value[1024];
    int has_val;
}Result;

Result result[1024];
//计数
int res_count = 0;

int main(){
    char rules[130];
    char prog_name[1024];
    //构建一个缓冲区：用于每个分词的处理。
    char current_token[1024];

    //第一步：构建解析字符串
    //先把整个读进来，再做解析
    if(scanf("%s",rules) != EOF){
        int len = strlen(rules);
        for(int i=0;i<len;i++){
            char c = rules[i];
            //载入有效参数
            //跳过冒号
            if(rules[i] == ':') continue;
            //载入有值参数
            if(i+1 < len && rules[i+1] == ':'){
                rule_map[(int)c] = 2;
            }//做好分支!!
            else{
                rule_map[(int)c] = 1;
            }
            
            

            
            //字母做索引
            //检查下一位是否是冒号；跳过冒号。
        }
    }





    //第二步：逐步解析。查表。分支判断
    //0.读取程序名
    if(scanf("%s",prog_name) == EOF) return 0;

    //1.循环逐步解析

    while(scanf("%s",current_token) != EOF){
        //0.看第一个是不是-
        if(current_token[0] != '-') continue;
        
        //1.是-，进入下一阶段：查表
        switch(rule_map[(int)current_token[1]]){
            //有参无值
            case 1:
                result[res_count].opt_name = current_token[1];
                result[res_count].has_val = 0;
                //计数增加！
                res_count++;
                break;
            //有参有值
            case 2:
                

                result[res_count].opt_name = current_token[1];
                result[res_count].has_val = 1;
                //立刻往下读取！
                if(scanf("%s",result[res_count].arg_value) != EOF){
                    res_count++;
                }
                else{
                    //报错
                    printf("%s: option requires an argument -- '%c'\n",prog_name,current_token[1]);
                    //直接终止程序
                    return 0;
                }
                break;
            case 0:
                //报错
                //这里无效的参数，还没有储存进result!打印current_token
                printf("%s: invalid option -- '%c'\n",prog_name,current_token[1]);
                return 0;
                
                
        }


    }



    //第三步：result打印
    //先打印：程序名
    printf("%s\n",prog_name);
    for(int i=0;i<res_count;i++){
        //分为有值和无值两种情况
        if(result[i].has_val == 0){
            printf("%c\n",result[i].opt_name);
        }
        else if(result[i].has_val == 1){
            printf("%c=%s\n",result[i].opt_name,result[i].arg_value);
        }
    }
    return 0;

}