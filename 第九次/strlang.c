#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int get_first_c_type(char* instruction){
    int i = 0;
    char c_1;
    while(instruction[i] != '\0'){
        //不是字母，不是方括号
        if(!isalpha(instruction[i]) && instruction[i] != ']' && instruction[i] != '['){
            
            c_1 = instruction[i];
            break;
        }
        //while i自增！
        i++;
    }
    //根据c_1情况返回值
    switch(c_1){
        case('.'):
            return 0;
        case('^'):
            return 1;
        case('$'):
            return 2;

    }
    //虽然题目保证输入合法，但是确定了返回值类型，还是要有返回值，否则函数运行到最后还没return ，会出问题
    return -1;
}

int get_sec_c_type(char* instruction){
    int i = 0;
    char c_2;
    int count = 0;
    while(instruction[i] != '\0'){
        //不是字母，不是方括号
        if(!isalpha(instruction[i]) && instruction[i] != ']' && instruction[i] != '['){
            count++;
            //先自增了，后续判断应是count == 2!
            if(count == 2){
                c_2 = instruction[i];
                break;
            }
        }
        i++;
    }
    //根据c_1情况返回值
    switch(c_2){
        case('.'):
            return 0;
        case('^'):
            return 1;
        case('$'):
            return 2;

    }
    return -1;
}

//每次都要重新解析，内存分配，数据量一大就要出问题了

//重复利用的数据：数据预处理 + 结构体缓存!
//读入解析规则，匹配类问题：先把东西存清楚！不必每次匹配都重新解析。。。
typedef struct{
    char c_1;
    char c_2;
    char* modifier_1;
    char* modifier_2;
    int len_1;
    int len_2;


}instruction_data;
//传结构体指针，预处理缓存
void pre_process(instruction_data* data,char* instruction){
    data->c_1 = get_first_c_type(instruction);
    data->c_2 = get_sec_c_type(instruction);
    //解析modifier
    //按照实际长度申请试试?每个都按最大来，容易超限，直接按照instrucion长度来。
    int len = strlen(instruction);
    //cmp:比较；复制：cpy
    //要先给结构体内的指针，分配内存，做好初始化？
    //然后直接用结构体中的指针去读
    data->modifier_1 = (char*)calloc(len,sizeof(char));
    data->modifier_2 = (char*)calloc(len,sizeof(char));
    //释放内存。
    //遍历是instrucion
    //计数变量:在循环外定义！
    int count = 0;
    for(int i=0;instruction[i] != '\0';i++){
        //计数变量:在循环外定义！
        // int count = 0;
        //索引减法留意越界！
        if( i>0 && instruction[i-1] == '['){
            if(count == 0){
                //两个字符串，搞清状况！遍历的是insturction
                int j = 0;
                while(instruction[i] != ']'){
                    // int j = 0;循环内定义留神！这样每次都为0啊，根本读不到！
                    data->modifier_1[j] = instruction[i];
                    j++;
                    i++;
            }
                count++;
            }
            else if(count == 1){
                
                int j = 0;
                while(instruction[i] != ']'){
                    // int j = 0;
                    data->modifier_2[j] = instruction[i];
                    j++;
                    i++;
            }
                
            
            }
            
        }
        

    }
    
    

    data->len_1 = strlen(data->modifier_1);
    data->len_2 = strlen(data->modifier_2);
     
    

}












//1.构建字符串数组，用于储存指令
//2.循环读取指令
//3.构建一个指令处理大函数
//4.构建9种情况，对应的处理辅助函数
//5.构建一个指令解析函数
//  是可以集成，但是感觉复杂度有点高，先分9种看看吧
//  1.解析指令类型，采用for循环 + 标示变量（反正方括号内只有字母）
//      根据标示变量情况确定类型（3*3 = 9种）
//      每种情况，给一个数字代号：1到9
//  2.确定类型，进入对应的辅助函数处理

//构建指令解析函数
//构建：分别获取第一个，第二个符号的函数

//没必要增实体，直接分支就可以了。。。
// int get_type(int c_1_type,int c_2_type){
//     int type = 0;
//     //按照c_1进行分类！
//     if(c_1_type == 0){
//         switch(c_2_type){
//             case(0):
//                 type = 1;
//                 break;
//             case(1):
//                 type = 2;
//                 break;
//             case(2):
//                 type = 3;
//                 break;
//         }
//     }
//     else if(c_1_type == 1){
//         switch(c_2_type){
//             case(0):
//                 type = 4;
//                 break;
//             case(1):
//                 type = 5;
//                 break;
//             case(2):
//                 type = 6;
//                 break;
//         }
//     }
//     else if(c_1_type == 3){
//         switch(c_2_type){
//             case(0):
//                 type = 7;
//                 break;
//             case(1):
//                 type = 8;
//                 break;
//             case(2):
//                 type = 9;
//                 break;
//         }
//     }
//     return type;



// }
//构建辅助函数
//1.两个.情况：原位删除+替换
void alter_case_1(char* str,char* modifier_1,char* modifier_2){
    //1.进行匹配
    //双指针法
    // int i=0;
    // int j=0;
    // //先找：需要替换的字符串是否存在
    // while(str[i] != '\0'){
    //     if(str[i] == modifier_1[j]){
    //         //关键：连续性
    //         if(str[i+1] != '\0' && modifier_1[j+1] != '\0' && str[i+1] == modifier_1[j+1]){
    //             j++;
    //         }
    //         //断裂：modifier指针归0
    //         else if(str[i+1] != modifier_1[j+1]){
    //             j = 0;
    //         }
    //     }
    //     //迭代前进
    //     i++;
    // }
    // //如果成功匹配连续，j理应到达空白符,则指令有效
    // //进行下一步：删除和替换。


    //子串寻找：strstr上号
    char* pos = strstr(str,modifier_1);
    //找到子串
    if(pos != NULL){
        //删除
        //memmove法处理。
        //分三种情况讨论，替换者和被替换者的长度
        int len_1 = strlen(modifier_1);
        int len_2 = strlen(modifier_2);
        // int len_str = strlen(str);
        
        // int len_tail = len_str - (pos - str);//指针相减出长度差，应该是
        int len_tail = strlen(pos + len_1);//这样算。。。跳过len_1后面才是tail
        //字符串长度比较：strlen，字符串内容比较:strcmp，不是直接判断啊
        if(len_1 == len_2){
            //memcpy复制。
            memcpy(pos,modifier_2,len_2 * sizeof(char));
        }
        else if(len_1 < len_2){
            //原来的比较短，先往后移位，空出位置，再复制
            //搬运：从pos+len_1开始到末尾整块。长度要多加1：'\0'
            //第一个是destination,第二个是source
            memmove(pos+len_2,pos+len_1,(len_tail+1)* sizeof(char));
            //然后复制
            memcpy(pos,modifier_2,len_2);
        }
        else if(len_1 > len_2){
            //原来的比较长，先复制，然后向前搬运移位
            //搬运：从pos+len_1开始到末尾整块。长度要多加1：'\0'
            
            
            memcpy(pos,modifier_2,len_2);
            //然后复制
            memmove(pos+len_2,pos+len_1,(len_tail+1)* sizeof(char));
        }
        

    }
}
//删除的辅助函数
//1.删除中间：确定长度，使用Memmove搬移后面，覆盖中间
void delete_mid(char* str,char* modifier_1){
    int len_1 = strlen(modifier_1);
    char* pos = strstr(str,modifier_1);
    int len = strlen(str);

    int tail_len = len - len_1 - (pos - str);
    //这里传进来，保证合法，直接开刀。
    //算了，还是加个检查吧。
    if(pos != NULL){
        //tail_len要加一，别忘了，最后的\0
        memmove(pos,pos+len_1,(tail_len + 1) * sizeof(char));
    }
}

//2.删除开头：确定长度直接移动字符串指针/memmove搬移
//但是：函数内部移动字符串指针：需要指针传递！
void delete_prefix(char* str,char* modifier_1){
    int len_1 = strlen(modifier_1);
    int len = strlen(str);
    // *str += len_1;稳健方法：memmove.....为什么？
    //从跳过前缀开始搬运到前面。
    memmove(str,str+len_1,(len - len_1 + 1) * sizeof(char));

}

//3.删除结尾：确定长度，直接用'\0'截断。
void delete_suffix(char* str,char* modifier_1){
    int len_1 = strlen(modifier_1);
    int len = strlen(str);
    //abcde de:len-2:d
    //举例检查。。。。直接减即可。。。
    str[len - len_1 ] = '\0';
}

//只要第二个符号是点，本质上都是替换：第一个符号，做好逻辑判断即可。
//第二个符号不是点。第一个符号做好逻辑判断，第二个符号在开头 / 结尾添加
//添加的辅助函数

//1.添加开头：搬移 + 覆盖
void prepend(char* str,char* modifier_2){
    int len_2 = strlen(modifier_2);
    int len = strlen(str);
    //memmove:第一个参数为destination，第二个参数为source
    memmove(str+len_2,str,(len+1) * sizeof(char));
    //cpy似乎不用+1？不需要那个\0。
    memcpy(str,modifier_2,len_2);
}

//2.添加末尾：strcat
void append(char* str,char* modifier_2){
    strcat(str,modifier_2);
}

//检查开头，结尾的函数
int check_prefix(char* str,char* modifier_1){
    int len_1 = strlen(modifier_1);
    for(int i=0;i<len_1;i++){
        if(str[i] != modifier_1[i]) return 0;
    }
    return 1;
}
int check_suffix(char* str,char* modifier_1){
    int len_1 = strlen(modifier_1);
    int len = strlen(str);
    for(int i=0;i<len_1;i++){
        //字符串末尾遍历：从len - 1 -i开始，否则发生越界
        if(str[len - i -1 ] != modifier_1[len_1 - i - 1]) return 0;
    }
    return 1;
}


//process,不需要修改结构体，也是指针传递，统一风格+内存8字节，快得多！
int process(char* str,instruction_data* data){
    // char c_1_type = get_first_c_type(instruction);
    // char c_2_type = get_sec_c_type(instruction);
    int match = 0;//整个flag
    //解析modifier
    //按照实际长度申请试试?每个都按最大来，容易超限，直接按照instrucion长度来。
    // int len = strlen(instruction);
    // char* modifier_1 = (char*)calloc(len,sizeof(char));
    // char* modifier_2 = (char*)calloc(len,sizeof(char));
    // //释放内存。
    // //遍历是instrucion
    // //计数变量:在循环外定义！
    // int count = 0;
    // for(int i=0;instruction[i] != '\0';i++){
    //     //计数变量:在循环外定义！
    //     // int count = 0;
    //     //索引减法留意越界！
    //     if( i>0 && instruction[i-1] == '['){
    //         if(count == 0){
    //             //两个字符串，搞清状况！遍历的是insturction
    //             int j = 0;
    //             while(instruction[i] != ']'){
    //                 // int j = 0;循环内定义留神！这样每次都为0啊，根本读不到！
    //                 modifier_1[j] = instruction[i];
    //                 j++;
    //                 i++;
    //         }
    //             count++;
    //         }
    //         else if(count == 1){
                
    //             int j = 0;
    //             while(instruction[i] != ']'){
    //                 // int j = 0;
    //                 modifier_2[j] = instruction[i];
    //                 j++;
    //                 i++;
    //         }
                
            
    //         }
            
    //     }
        

    // }
    //如无必要，勿增实体
    // int type = get_type(c_1_type,c_2_type);
    //理清题意：modifier1符合题意，才进行modifier2处理
    //指针传递，用箭头data->c_1,解开引用 + 取值
    int c_1_type = data->c_1;
    int c_2_type = data->c_2;
    

    if(c_1_type == 0){
        //前置判断
        if(strstr(str,data->modifier_1) != NULL){
            match = 1;
            switch(c_2_type){
            case 0:
                alter_case_1(str,data->modifier_1,data->modifier_2);
                break;
                //删，在开头添加。
            case 1:
                delete_mid(str,data->modifier_1);
                //在开头添加
                prepend(str,data->modifier_2);
                
                break;
            case 2:
                
                delete_mid(str,data->modifier_1);
                //在结尾添加
                append(str,data->modifier_2);
                
                break;
            

        }
        }
       
    }
    else if(c_1_type == 1){
        //开头的情况
        if(check_prefix(str,data->modifier_1)){
            match = 1;
            delete_prefix(str,data->modifier_1);
            switch(c_2_type){
            case 0:
            //这里前面已经删除了，不用alter，直接加前缀
               
            // alter_case_1(str,modifier_1,modifier_2);
                prepend(str,data->modifier_2);
                break;
                //删，在开头添加。
            case 1:
                
                    
                    //在开头添加
                    prepend(str,data->modifier_2);
                
                break;
            case 2:
                
                    append(str,data->modifier_2);
                
                break;
            

        }

        }
    }
    else if(c_1_type == 2){
        //结尾的情况
        if(check_suffix(str,data->modifier_1)){
            match = 1;
            delete_suffix(str,data->modifier_1);
            switch(c_2_type){
                //在结尾原位，相当于在结尾添加
            case 0:
                append(str,data->modifier_2);
                break;
                //删，在开头添加。
            case 1:
                
                    
                    //在开头添加
                prepend(str,data->modifier_2);
                
                break;
            case 2:
                
                append(str,data->modifier_2);
                
                break;
            

        }

        }
    }
   
    return (match) ? 1 : 0;
    
}








// char* instructions[400] = {0};这样出来的是空指针！
//字符串数组：二维数组即可(本质是指针数组。。。)
// char* instructions[400][256];不要星号啊
//但是256太小了直接用指针数组就可以：范围关注：总和不超10的六次方。
//声明指针数组：指针为空，需要后续动态分配
//不直接分配，节省堆栈内存，后续利用缓冲区动态分配。
char* instructions[400];
//留意范围，总体不超过10的六次方。要看最后范围，不只是输入的范围
char str[1000001] = {0};
char buffer[500005] = {0};//读取指令的缓冲区

int main(){
    int n;
    scanf("%d",&n);
    instruction_data data[400];
    //遍历读取指令
    for(int i=0;i<n;i++){
        scanf("%s",buffer);
        instructions[i] = (char*)calloc(strlen(buffer) + 1,sizeof(char));
        //用了calloc要好好释放。。。
        //先读缓冲区，动态分配，在strcpy拷贝
        strcpy(instructions[i],buffer);
        pre_process(&data[i],instructions[i]);
    }
    //构建结构体数组 + 预处理

    //读取原始字符串
    scanf("%s",str);
    //遍历处理指令
    // for(int i=0;i<n;i++){
    //     process(str,instructions[i]);
    // }
    //关注循环逻辑！是每次匹配到就重头匹配一次！！！！！审题。。最关键了
    //while1配合process成功匹配返回值
    int match = 0;
    while(1){
        //循环头重置标识变量！
        match = 0;
       for(int i=0;i<n;i++){
        // if(process(str,instructions[i])) continue;不是内部continue
        //还是用标示变量吧。。
        if(process(str,&(data[i]))){
            match = 1;
            //匹配到，跳出循环，从头再来。
            break;
        }
 }
        if(match) continue;
        else{
            break;
        }
        
    }

    //打印
    //动态分配释放
    for(int i=0;i<n;i++){
        free(instructions[i]);
        //函数内申请的内存，也在堆上，最后统一释放预处理时申请的内存
        free(data[i].modifier_2);
        free(data[i].modifier_1);
    }
    printf("%s",str);
    return 0;

}