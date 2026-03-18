#include <stdio.h>
#include <stdlib.h>
//完整遍历，定位到第一个字符匹配，向后检查，然后打印？
//习惯：先传入主串，再传入子串
void find_substr(char* str,char* substr){
    int i= 0;
    int first = 1;
    char first_c_of_sub = *(substr);
    //移动相应步长，再解引用：str[i] = *(str + i)
    while(*(str+i) != '\0'){
        //出现一个匹配，进入判断
        if(*(str+i) == first_c_of_sub){
            //设置标示变量！
            int check = 1;
            //再度遍历子字符串
            int j=0;
            while(*(substr+j) != '\0'){
                //考虑索引越界，未定义行为
                if(*(str+i+j)== '\0' || *(substr+j) != *(str+i+j)){
                    check = 0;
                    //early return ,一错就跳出！
                    break;
                }
                j++;

            }
            if(check){
                //flag方法
                if(first == 0){
                    printf(" ");
                }
                else{
                    first = 0;
                }
                //检查出来直接打印，省得再搞数组了
                printf("%d",i);
            }
            
        }

        i++;

    }



}

void find_substr_double_pointer(char* str,char* substr){
    //双指针法：主串一个指针递进
    //每一步，再两个指针共同递进，看子串相应指针能不能走到末尾
    int first = 1;

    //统一命名方式
    char *mainstr = str;
    
    while(*(mainstr) != '\0'){
        char* p_main = mainstr;
        char* p_sub = substr;
        //条件判断，双指针前进！
        //记得解引用！
        while(*p_main != '\0' && *p_sub != '\0' && *p_main == *p_sub){
            p_main++;
            p_sub++;
        }

        //看子串指针是否走到了末尾
        if(*p_sub == '\0'){
            if(first == 0){
                    printf(" ");
                }
                else{
                    first = 0;
                }
                //指针相减算出下标
                printf("%d",mainstr - str);
        }

        //主串指针后移：自增：移动一个元素的长度
        mainstr++;
    }


}



int main(){
    //10的5次方是100000而非10000
    char* substr = (char*)calloc(100000,sizeof(char));
    char* str = (char*)calloc(100000,sizeof(char));

    //读取
    scanf("%s",str);
    scanf("%s",substr);
    find_substr_double_pointer(str,substr);
    //释放内存！
    free(str);
    free(substr);
    return 0;

}