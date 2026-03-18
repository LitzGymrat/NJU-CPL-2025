#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int check(char *str)
{
int len = strlen(str);
if (len != 9)
{
    return 0;//直接返回！不再进行后续判断！
}

if (str[0] != '2' || str[1] != '5')
{
    return 0;//直接返回！不再进行后续判断！
    // check = 0;
}
//在循环体中每次计算字符串长度：O(n^2) 应该先维护一个长度，避免每次计算
// for (int i = 0; i < strlen(str); i++)
for (int i = 0; i < len; i++)
{
    if (isdigit(str[i]) == 0)
    //isdigit为否返回0，但是为真不一定返回1！（C语言标准）返回非零值！
    {

        return 0;
    }
}

return 1;
}

int main()
{
    int n;
    scanf("%d", &n);
    char *str = (char *)calloc(22, sizeof(char));
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        //不需要每次清空！
        //每次重新读取：覆盖掉原来的，并且于新的末尾填上结束符\0
        scanf("%s", str);



            int len = strlen(str);

            if (check(str))
    {
                count++;
    }

    //         for (int j = 0; j < len; j++)
    // {
    //             str[j] = 0;
    // }
}
    printf("%d\n", count);
    //释放内存！
    free(str);
    return 0;
}