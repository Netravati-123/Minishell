#include "shell.h"
int pid;
char *external_cmd[152];
 char *shell_prompt; 
 int last_status=0;
 
void signal_handler(int signum) //main variable declare
{
    
         if(signum==SIGINT)
        {
            //if pid==0
            printf("\n"); 
             if(pid==0)
             {       
                printf("%s",shell_prompt);
            
                fflush(stdout);
             }
        }
        else if(signum==SIGTSTP)
        {
            //ifpid==0
            printf("\n");
            if(pid==0)
            {
                printf("%s",shell_prompt);
                fflush(stdout);
            }
        }
    }

void scan_input(char *prompt,char *input_str)  //Accepting commands from the user 
{
    shell_prompt=prompt;
    signal(SIGINT,signal_handler);//register signal
    signal(SIGTSTP,signal_handler);
     extract_external_commands(external_cmd);

    while(1) //again and again we want prompt 
    {
        //printf("%s",prompt);
        printf("\033[1;32m%s\033[0m", prompt);
        fflush(stdout);
        //scanf("%[^\n]",input_str);
        if(fgets(input_str, 100, stdin) == NULL)
        {
            break;
        }
        int i;

        for(i = 0; input_str[i] != '\0'; i++)  //avoid newline in command
        {
            if(input_str[i] == '\n')
            {
                input_str[i] = '\0';
                break;
            }
        }
        
        //check the input_str contains PS1=or not
        //if it is PS1= strncmp()
        if(strncmp(input_str,"PS1=",4)==0)
        {
            if(strchr(input_str,' ')==NULL) //check the input_str contanis space or not
            {
                //if space is not present
                strcpy(prompt,input_str+4);
                strcat(prompt," ");
            } 
            else
            {
                printf("PS1:command not found\n"); //if space is present  //print error
            }   
        }
        //false
        else
        {
            char *cmd=get_command(input_str); //only pointing to cmd not option
            int ret=check_command_type(cmd,external_cmd);
                if(ret==BUILTIN)
                {
                    //logic for executing internal cmd
                    printf("Built-in command: %s\n",cmd);
                    execute_internal_commands(input_str);
                     
                }
                else if(ret==EXTERNAL)
                {
                    //logic for external cmd
                    printf("external command: %s\n",cmd);
                   pid=fork();
                    if(pid > 0)
                    {
                        int status;
                        int child_pid = pid;

                        if(waitpid(child_pid, &status, WUNTRACED) > 0)
                        {
                            if(WIFSTOPPED(status))
                            {
                                printf("\nProcess suspended\n");
                                insert_first(child_pid);
                            }
                            else if(WIFEXITED(status))
                            {
                                last_status = WEXITSTATUS(status);
                            }
                            else if(WIFSIGNALED(status))
                            {
                                last_status = 128 + WTERMSIG(status);
                            }
                        }

                        pid = 0;
                    }
                  else if (pid==0)
                    {
                        //child
                    signal(SIGINT,SIG_DFL); //change to default behavour
                    signal(SIGTSTP,SIG_DFL);
                    execute_external_commands(input_str);
                    exit(1);
                    }
                else
                {
                    //print error
                    perror("fork");
                }
           
            }
            else
            {
                printf("%s:command not found\n",cmd);
            }
        }

     }
}
