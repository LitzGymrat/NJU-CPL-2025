#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
//1.数据结构和算法的职责理解
//数据结构：用简单清晰的方式储存最本质的信息：是什么
//算法：尝试对数据结构建立信息的映射：怎么算

//键盘：用二维数组的索引，正常存储键盘的布局；
//储存静态信息
//算法：坐标换算，建立坐标和字母的映射

//忌：太具体的储存
//简单储存；计算优化


//进行动态运算！

//建立数据结构前：识别问题的本质结构：
//键盘：3行10列，每个2 * 2位置

//除以二即变为离散！
//！！不标准布局：
//！！处理好偏移量即可

//常量声明习惯：不变量

//是什么：静态数据
const char keyboard[3][10] = {
    //数组初始化维度一致
    //每行长度相同 若没有，应用' '空格填上
    {'Q','W','E','R','T','Y','U','I','O','P'},
    {'A','S','D','F','G','H','J','K','L',' '},
    {'Z','X','C','V','B','N','M',' ',' ',' '}


};
//数据结构化
//2.结构体定义位置靠前！

typedef struct point{
    float x;
    float y;

}point;

//3.动态计算：坐标到布局的映射：离散化
//通过坐标获取字符：命名为get_key_at_coord
char get_key(float x,float y){
    //找到规律！：将坐标除以2，转换为整型（向下取整，相当于）
    int row = (int)(y/2);
    

    //处理每一行偏移量
    float adjusted_x = x - row;

    int col = (int)(adjusted_x/2);
    
        return keyboard[row][col];
    
}


//4.离散采样法：找到线段经过的所有按键

void get_keys_on_segment(point p1,point p2,char* keys){
    //构建一个移动变量
    int count = 0;
    //按照不同步长进行离散采样

    //每次循环：处理一个点！相当于把线段切分成1000份！

//只进行一次，切分足够短的步长！

    //保证可以完整采样
    //避免重复在某个键采样：维护上一次的字母用于检查
    char last = '\0';
    char k_start = get_key(p1.x,p1.y);
    char k_end = get_key(p2.x,p2.y);
    //从0开始！完整记录
    if(k_start != k_end){
        for(int i = 0; i<=1000;i++){
        float t = i / 1000.0;//.0除法而非整数除法
        
        float x = p1.x + t*(p2.x - p1.x);
        
        float y = p1.y + t*(p2.y - p1.y);
        
        char k = get_key(x,y);

        
        //去重以及跳过空的字母
        //关键字也被去重了！
        if(k != last && k != ' '){  
            //count++：先运算后自增
            if(k == k_start || k == k_end){
                keys[count++] = k;
            //更新记录者
                last = k;
            }
            else{
                //k+32转小写
                //使用标准函数转换：可读性更好
                keys[count++] = tolower(k);
                //储存的last应为处理前的字母！
                last = k;
            }
        }
    }
    }
    else{
        keys[count++] = k_start;
        keys[count++] = k_end;
    }
    //最后加上终止符
    keys[count] = '\0';

}


//5.正则表达式匹配：
//一：最终路径序列 

//1.传入所有点形成的数组，传入最终路径序列（出参））
//2.分解与组合思想：两个两个点进行遍历，分别得到结果序列，按照正确的规则依次头尾相接
//头尾相接留意头和尾的去重处理
//运用索引自增算法[len++]

                                //此处传入的数组应该先初始化好（职责分离）




void generate_path(point* points,char* final_path_out,int n){
    int final_len = 0;
    //构建一个长度变量，因为最终不定长，需要边遍历边记录
    //每次处理两个，到n-1

    //设置第一次的起点

    final_path_out[0] = get_key(points[0].x,points[0].y);
    final_len++;
    for(int i=0;i<n-1;i++){
        //！数组初始化方式！
        //显式初始化第一个元素。隐式初始化剩余元素
        //0 和 '\0' ASCII码一般相同
        char segment_path[100] = {0};
        point p1 = points[i];
        point p2 = points[i+1];
        get_keys_on_segment(p1,p2,segment_path);

        //遍历一个线段的路径，进行整合
        //如何达成分解？每个线段后的'\0'!结束符标示的重要性
        //由于每次的结束处是下一处的开始处：跳过第一个字母
        //
        //前面第一次需要先设置好起点！
        for(int j=1;segment_path[j] != '\0';j++){
                    //索引自增算法
            final_path_out[final_len++] = segment_path[j];
            

        }

    }

    final_path_out[final_len] = '\0';

    //完成读取与整合，下一步进行关键点匹配
    //！顺序匹配：构建一个全局索引,不断向前，确保每个位置相对应
    


}

//6.根据最终表达式序列和关键点数组进行检查

int word_check(char* word,char* final_path_out){
    //对于非关键点采用贪婪策略
    //如何断定是否完全匹配？——构建一个匹配记录者，每个字母进行一次匹配就++，看最后能否到词的长度！
    //双指针贪婪匹配:一个在目标数组移动，一个在规则数组移动
    //谁是主导？此处规则主导！一个一个状态来！
    int check_i = 0;
    int word_i = 0;
    
    while(final_path_out[check_i] != '\0'){
        if(isupper(final_path_out[check_i])){
            char key = final_path_out[check_i];

            //更加清晰的状态机思路：每个循环，规则指针只移动一次！


            //关键词匹配：至少出现的次数
            // while(final_path_out[check_i] == word[word_i]){
            //     check_i++;
            //     word_i++;
            // }
            //不够次数的错误
            // if(final_path_out[check_i] == key && word[word_i]!=key){
            //     return 0;

            // }
            // //至少出现的次数吃完后，继续吃相同的字母
            // while(word[word_i] == key) word_i++;
            
            //关键点：至少出现一次
            if(final_path_out[check_i] != word[word_i]){
                return 0;
            }
            word_i++;
            //重复关键点处理：条件贪婪
            //后面不跟关键点才贪婪
            //最后一个关键点：需要贪婪
            if (final_path_out[check_i+1] != key){
                while(word[word_i] == key) word_i++;
            }

        }
        else if(islower(final_path_out[check_i])){
            while(word[word_i] == toupper(final_path_out[check_i])) word_i++;
            
        }
        
        //每次循环结束，进入下一状态
        check_i++;
        
       

    }
    return (word_i == strlen(word)) ? 1:0;
}


int main(){
    point points[101];
    int n,word_count;
    char* final_path_out = (char*)calloc(2000,sizeof(char));
    char* word = (char*)calloc(2000,sizeof(char));
    scanf("%d",&n);
    //读取坐标
    for(int i=0;i<n;i++){
        scanf("%f %f",&points[i].x,&points[i].y);
    }

    //生成规则字符串
    generate_path(points,final_path_out,n);
    printf("%s\n",final_path_out);

    //读取单词并判断
    scanf("%d",&word_count);
    for(int i=0;i<word_count;i++){
        //每次读取会覆盖，不需额外清空？
        scanf("%s",word);
        if(word_check(word,final_path_out)){
            //换行
            printf("%s\n",word);
        }







    }
   //释放内存！在动态分配的时候，就写下来，免得后面忘记
    free(word);
    free(final_path_out);
    return 0;


}