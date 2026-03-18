#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
//0.动态分配一个字符串
//1.fgets读取整行，记得处理换行符
//2.特殊处理第一个字符
//大循环终止符前的字符串
//3.接下来while循环直到是空格，进行大小写转换
//4.下一个再做首字母检查，然后再进while循环

void alpha_trans(char* str){
    //先判断第一个
    //需要赋值！！！！不是说一个toupper / tolower就完事啦 *(str) = toupper(*str);包括右移运算也是！！a = a>>2!
    if(!isupper(*str)) *(str) = toupper(*str);

    //后续大循环
    int i = 1;
    while(*(str + i) != '\n' && *(str + i) != '\0'){
        //没有到空格 / 末尾
        while(*(str + i) != ' ' && *(str + i) != '\n' && *(str + i) != '\0'){
            if (isupper(*(str + i))) *(str + i) = tolower(*(str + i));
            i++;
        }
        //到这里，应该是到了空格或者末尾
        //处理空格的下一个：首字母
        if(*(str + i) == ' '){
            i++;
            if(!isupper(*(str + i))) *(str + i) = toupper(*(str + i));
            //再到首字母的下一个
            i++;
        }


    }
}
void alpha_trans_state_machine(char* str){
    int i=0;
    //第一个首字母，状态自然为1
    int is_word_start = 1;
    //while终止条件 
    while(str[i] != '\n' && str[i] != '\0'){
        //如果是空格，就把状态设置为1，然后跳过
        //自动跳过空格
        if(str[i] == ' '){
            is_word_start = 1;
        }
        //如果不是空格，根据当前状态进行分支：单词开头 / 单词内
        else{
            if(is_word_start){
                str[i] = toupper(str[i]);
                //处理完开头，状态转为单词内
                is_word_start = 0;
            }else{
                str[i] = tolower(str[i]);
        }
        }
        i++;
    }


}



int main(){
    //一个Char占4字节？
    //一个char占1个字节！8bit！int 占4个字节！
    char* str = (char*)calloc(10000,sizeof(char));
    //fgets读取整行有空格的使用！
    //这里是char* str，指针储存的是地址，与char str[]（在数组退化之前）不同，后者可以表示整块内存   
    fgets(str,10000,stdin);
    //？换行符如何处理？
    alpha_trans(str);
    printf("%s\n",str);
    //释放内存！
    free(str);
    return 0;
}