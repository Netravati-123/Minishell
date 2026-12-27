#include<stdio.h>
 #include <stdlib.h>
 #include "shell.h"
int main()
{
    system("clear");   //to get shell at top,clear console screen
    //printf("minishell$:");//instead of hardcoding ,
    char prompt[100]="minishell$: ";
    char input_str[100];
    char *external_cmd[100]={NULL};
    //extract_external_commands(external_cmd);
    //while(1)
    {
        scan_input(prompt,input_str);
    }
    return 0;
}