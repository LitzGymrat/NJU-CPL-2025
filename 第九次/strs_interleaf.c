#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
//交错函数部分
//1.双指针遍历
//2.迭代条件：到达连续字符数 / 到达末尾
//3.终止条件：一个字符串读完 / s3达到size-1
//4.检查：若没有达到size-1，另一个字符串进行填充。
//5.以\0结尾终止字符串

//主函数部分
//多次循环读取：利用strtok,strcpy去读取格式化字符串。。。

//！//长度 vs 内存的考量
//字符串逻辑长度：不算末尾\0
//占用的内存：必须算！[size-1] = '\0',calloc分配，自带终止符
void interleaveString(char* s1, char* s2,char* stringToInterleave,int d1,int d2,int size){
    int len_1 = strlen(s1);
    int len_2 = strlen(s2);
    
    //三个指针
    int i1 = 0;
    int i2 = 0;
    int j = 0;
    while(i1 < len_1 && i2 < len_2 && j < size - 1){
        //第一个字符串
        //两个边界，三种情况
        //两个不出界
        
        //能否合并一下呢，调整循环体判断条件
        //注意是s1[i1]和s2[i2]不为终止符！
        for(int i = 0;(i<d1) && (j < size-1) && (s1[i1] != '\0');i++){
                stringToInterleave[j] = s1[i1];
                i1 += 1;
                j += 1;
            }
        for(int i = 0;(i<d2) && (j < size-1) && (s2[i2] != '\0');i++){
                
                stringToInterleave[j] = s2[i2];
                i2 += 1;
                j += 1;
            }
        

        
    }
    
    //完了检查是否有剩余。
    //若size没达到，只可能有一个字符串有剩余
    while(j < size - 1 && i1 < len_1){
        //注意j和i1的情况，此时应该是“下一个”
        stringToInterleave[j] = s1[i1];
        i1 += 1;
        j += 1;
    }
    while(j < size - 1 && i2 < len_2){
        //注意j和i1的情况，此时应该是“下一个”
        stringToInterleave[j] = s2[i2];
        i2 += 1;
        j += 1;
        
    }


    

}

//封装一个读取函数
void get_data(char* str,char* s1,char* s2,char* d1_s,char* d2_s,char* size_s,int* d1,int* d2,int* size){
    char* token = strtok(str,";");
        strcpy(s1,token);
        //第二次操作
        token = strtok(NULL,";");
        strcpy(s2,token);
        //三
        token = strtok(NULL,";");
        strcpy(d1_s,token);
        //四
        token = strtok(NULL,";");
        strcpy(d2_s,token);
        //五
        token = strtok(NULL,";");
        strcpy(size_s,token);

        //字符串转数字！atoi!
        //指针传递！改值！
        *size = atoi(size_s);
        *d1 = atoi(d1_s);
        *d2 = atoi(d2_s);




        
}

int main(){
    int n;
    scanf("%d",&n);
    //分配一个大字符串，供strtok使用
    char* str = calloc(10000,sizeof(char));
    for(int i=0;i<n;i++){
        int size,d1,d2;
        char* s1 = calloc(1001,sizeof(char));
        char* s2 = calloc(1001,sizeof(char));
        //要用strtok读取，得先用字符串储存。。。
        char* d1_s = calloc(6,sizeof(char));
        char* d2_s = calloc(6,sizeof(char));
        char* size_s = calloc(6,sizeof(char));
        //strtok的打开方式
        scanf("%s",str);
        //返回指向第一个字符的指针
        //将第一个分号修改为'\0'
        //多次将原字符串中的;更换为'\0'
        //太复杂了，封装成函数。
        get_data(str, s1, s2,d1_s,d2_s,size_s,&d1,&d2,&size);
        char* s3 = calloc(size,sizeof(char));
        interleaveString(s1,s2,s3,d1,d2,size);
        printf("%s\n",s3);
        
    }
    return 0;
}