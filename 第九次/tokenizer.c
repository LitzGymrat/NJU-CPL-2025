#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>







int error = 0;

//1.编写process函数
//辅助函数
//1.判断是否为保留字
//2.判断是否为整数
//3.判断是否为浮点数
//4.判断是否为运算符
//5.判断是否为变量

//1.判断是否为保留字
const char *reserved [16] = { "const", "int","float", "double", "long", "static", "void", "char", "extern", "return", "break", "enum", "struct", "typedef", "union", "goto" };
//全局变量，直接调用即可。
int is_reserved(char* str){
    //循环：<len
    for(int i=0;i < 16;i++){
        //strcmp:字符串相等返回0
        if(!strcmp(str,reserved[i])){
            return 1;
        
        }
    }
    return 0;

}

//2.判断是否为整数
int is_integer(char* str){
    //考虑空字符的特判
    //是str[0]而非str.....
    if(str[0] == '\0') return 0;
    for(int i=0;*(str+i) != '\0';i++){
        //检查每个字符，有一个不是数字，就return 0
        //isdigit为真，返回非零值！
        //直接用逻辑判断
        if(!isdigit((unsigned char)*(str+i))) return 0;
    }
    return 1;
}

//3.判断是否为浮点数
int is_float(char* str){
    //浮点只能出现一次。
    //而且必须要有数字出现
    int digit_count = 0;
    int dot_count = 0;
    for(int i=0;*(str+i) != '\0';i++){
        //如果出现非数字，非点,return 0
        //isdigit:直接用逻辑判断符
        if(!isdigit((unsigned char)*(str+i)) && *(str+i) != '.') return 0;
        //出现点，看是第几次
        else if(*(str+i) == '.'){
            dot_count++;
            if(dot_count > 1) return 0;
        }
        //数字要出现一次
        //之前的经验：isdigit正确时返回非零值，不一定是1！
        if(isdigit((unsigned char)*(str+i)) && digit_count == 0) digit_count++;
    }
    //浮点必须出现一次！
    if(digit_count == 0 || dot_count == 0) return 0;
    return 1;

}

//4.判断是否为运算符
//运算符？
const char *operator [11] = {"+", "-", "*", "/", "=", "==", "!=", ">=", "<=", ">", "<"};
int is_operator(char* str){
    //i < len
    for(int i=0;i < 11;i++){
        if(!strcmp(str,operator[i])){
            return 1;
        
        }
    }
    return 0;


}

//5.判断是否为变量
int is_variable(char* str){
    //！把否定句转化为肯定句！
//第一个字符不能为数字————第一个字符只能为下划线或者字母！
    if(str[0] != '_' && !isalpha((unsigned char)str[0])) return 0;
//接下来：不是数字或下划线或者字母
    for(int i=1;*(str+i) != '\0';i++){
        //检查每个字符，有一个不是数字，就return 0
        //错误，是返回非零值！
        if(!isdigit((unsigned char)*(str+i))&& !isalpha((unsigned char)*(str+i)) && *(str+i) != '_') return 0;
    }
    return 1;
}

//编写process函数
//先构建一个储存输出的字符串。
//维护一个输出字符串长度的变量
//分别判断，如果都错误，直接输出编译错误，终止程序exit(1)
//判断正确，储存，退出

// char* output[20000] = {0};
//别多加*了。字符数组。
char output[20000] = {0};
int output_len = 0;
void process(char* str){
    //分别调用辅助函数判断
    //使用strcat进行字符串末尾拼接。
    //记得用空格隔开。
    if(is_reserved(str)){
        strcat(output,"reserved ");
    }
    else if(is_integer(str)){
        strcat(output,"integer ");
    }
    else if(is_float(str)){
        strcat(output,"float ");
        
    }
    else if(is_operator(str)){
        strcat(output,"operator ");
    }
    else if(is_variable(str)){
        strcat(output,"variable ");
    }
    else{
        //辅助函数要严丝合缝。处理空字符
        if(str[0] != '\0'){
            // puts("Compile Error");
            //错误退出，也释放内存
            // free(str);exit(1)会自动释放内存！偏移的指针可能出问题！
            //exit：OJ忌用，改用全局变量error
            error = 1;
        }
    }




}

//处理最后没有分号的CE：不知道什么时候遇到最后一行
//设置全局的状态机，flag:每次遇到分号为1，遇到单词为0，要求最后跳出循环为1.
int is_completed = 0;

int main(){
    //较小，直接静态分配，降复杂度。
    // char s[4096] = {0};
    //为什么不行？数组 vs 指针？
    char* s_original = (char*)calloc(4096,sizeof(char));
    //calloc一开始分配的内存地址，要保护好。
    
    
//这里相当于每次读一个用空格隔开的文本，有些有分号，有些没分号。
//如果有分号的话，就继续找分号。
//没有分号，不进入循环（一个语句中间的词语的大部分情况，应该是）

//不漏：没东西可读了，返回EOF。若最后一个单词返回，那么少读了一个就报错了。
    while (scanf ("%s", s_original) != EOF) { // 忽略空白符的同时持续读入字符串
        //先读入原始字符串。然后。
        //读取储存，和解析迭代分离！
        //建立一个新的临时指针遍历，避免修改原始指针，影响内存释放!
    //释放是只能释放原始指针！
        char* s = s_original;
        
    //每次读到，先设为0
        is_completed = 0;
        for (char *pos = strchr (s, ';'); // 找到 s 中分号第一次出现的位置
        pos; // 若能找到分号，即 pos 不为空时，进入 / 继续循环
        s = pos + 1, pos = strchr (s, ';')) { // 循环找到下一个分号，（找出剩下所有分号
        *pos = 0; // 将分号替换为字符串结束符 '\0'
    //遇到分号，状态更新
        is_completed = 1;
        process (s);  // 处理从 *s 到 *pos 的字符串，已经没有分号
    //一个分号——一个语句——加上换行符。
        strcat(output,"\n");
        //！循环一次后，必定会执行s = pos + 1！s到下一个。,pos找分号，然后再判断pos是否为空。。。
        
    // 这里需要补充一行，留给你自己思考
  }
  //最后一次，处理完分号，s到了最后，s = pos+1，会有空字符，需要加特判
  //直接在这里早点加特判，比加在整数那里，更稳定，避免不合法输入进入分支
  // 处理最后一个分号之后的字符串
  //这里是，最后一个分号之后，要把is_completed = 0。(貌似是专门针对最后无分号的情况)
    if(s[0] != '\0'){
        process (s);
        is_completed = 0;
  }
   
}
//到这里，已经跳出循环，缓冲区读完了，s是EOF
// 如何特判结尾无分号的 CE 情况，留给你自己思考。
    if(is_completed != 1 || error){
        puts("Compile Error");
        
        //exit：OJ忌用，改用全局变量error
        free(s_original);
        return 0;
    }

//打印
//输出Output
    printf("%s\n",output);


    free(s_original);
    return 0;
}