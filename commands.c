/*builtin commands*/
#include<stdio.h>
#include<string.h>
#include<stdlib.h>


	char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};
						
#include "shell.h"
void extract_external_commands(char *external_cmd[])
{
	//step1: open a file in read mode and read till\n
	FILE *fp;
	char ch;
	int len=0;
	char word[100];
	int i=0;
	fp=fopen("external_cmd.txt","r");
	if(fp==NULL)
	{
		printf("File not opened\n");
		return;
	}
	while(fscanf(fp, "%99s",word)==1&&i<151)
	{
	external_cmd[i]=malloc(strlen(word)+1);//step3 : allocate a col memeory basedon the length
	
	strcpy(external_cmd[i],word);
	i++;
	}//step2: take a length of a first command
	external_cmd[i]=NULL;
	fclose(fp);
}
char *get_command(char *input_str)
{
	//fetch the first command  word ->input_str=>ls -l
	static char command[100];
	int i=0;
	//fetch only ls and return
	while(input_str[i]!=' '&&input_str[i]!='\t'&&input_str[i]!='\n'&&input_str[i]!='\0')
	{
		command[i]=input_str[i];
		i++;
	}
	command[i]='\0';
	return command;
}	
int check_command_type(char *cmd,char *external_cmd[])
{
	int i;
	//check internal commands 
	//so,comapre cmd[] with builtin[][]
	for(i=0;builtins[i]!=NULL;i++)
	{
		if(strcmp(cmd,builtins[i])==0)
		{
			//if it is matching ,then it is internal cmd
			return BUILTIN;
		}
	}
	
		//compare cmd[] with external_cmd[][]
		for(i=0;external_cmd[i]!=NULL;i++)
		{
			if(strcmp(cmd,external_cmd[i])==0)
			{
				//if it is matching
			return EXTERNAL;
			}
		}
		
		return NO_COMMAND;
}

void execute_internal_commands(char *input_str)
{
	/* cd
	   pwd
	   exit
	*/
	//check the input_str contains cd or not->strncmp
	if(strncmp(input_str,"cd",2)==0)
	{
		chdir(input_str+3);
	}
	//check the input_str contains pwd or not
	else if(strcmp(input_str,"pwd")==0)
	{
		//if it is pwd
		char buff[50];
		getcwd(buff,50);
		printf("%s\n",buff);
	} 
	//checkthe input_str contains exit or not
	else if(strcmp(input_str,"exit")==0)
	{
		//if it is exit
		exit(0);
	}
}
void execute_external_commands(char *input_str)
{
	//convert 1D array into input_str[] to 2d arr[][]
	//check pipe is present or not
	//pipe is not present callexecvp
	//pipe is present
	//write a logic of npipe
	// N pipe logic
	
    char *commands[100];
    char *arr[100][100] = {{NULL}};

    int cmd_count = 0;
    int i, j;

    char *word;
    char *save1;
    char *save2;

    // Step 1: Check whether pipe is present
    if(strchr(input_str, '|') == NULL)
    {
        // No pipe: convert 1D string into argument array

        i = 0;

        arr[0][i] = strtok(input_str, " \t\n");

        while(arr[0][i] != NULL && i < 99)
        {
            i++;
            arr[0][i] = strtok(NULL, " \t\n");
        }

        // Execute external command
        execvp(arr[0][0], arr[0]);

        perror("execvp");
        exit(1);
    }

    // Step 2: Pipe is present
    // Separate commands using |

    word = strtok_r(input_str, "|", &save1);

    while(word != NULL && cmd_count < 100)
    {
        commands[cmd_count] = word;
        cmd_count++;

        word = strtok_r(NULL, "|", &save1);
    }

    // Step 3: Convert each command into 2D argument array

    for(i = 0; i < cmd_count; i++)
    {
        j = 0;

        arr[i][j] = strtok_r(commands[i], " \t\n", &save2);

        while(arr[i][j] != NULL && j < 99)
        {
            j++;

            arr[i][j] = strtok_r(NULL, " \t\n", &save2);
        }
    }

    // Step 4: N pipe logic

    int fd[2];
    int prev_fd = -1;
    int pid;
    int pids[100];

    for(i = 0; i < cmd_count; i++)
    {
        // Create pipe except for last command

        if(i < cmd_count - 1)
        {
            if(pipe(fd) == -1)
            {
                perror("pipe");
                exit(1);
            }
        }

        pid = fork();

        if(pid == 0)
        {
            // Child process

            // Read from previous pipe
            if(prev_fd != -1)
            {
                dup2(prev_fd, STDIN_FILENO);
                close(prev_fd);
            }

            // Write into next pipe
            if(i < cmd_count - 1)
            {
                close(fd[0]);

                dup2(fd[1], STDOUT_FILENO);

                close(fd[1]);
            }

            // Execute current command
            execvp(arr[i][0], arr[i]);

            perror("execvp");
            exit(1);
        }
        
			else if(pid > 0)
		{
    		// Parent process
    		int status;

    		waitpid(pid, &status, WUNTRACED);

    		if(WIFSTOPPED(status))
    		{
       			 printf("\nProcess suspended\n");
    		}
		}
            // Parent process

            /*pids[i] = pid;

            if(prev_fd != -1)
            {
                close(prev_fd);
            }

            if(i < cmd_count - 1)
            {
                close(fd[1]);
                prev_fd = fd[0];
            }*/
        else
        {
            perror("fork");
            exit(1);
        }
    }

    // Close remaining file descriptor
    if(prev_fd != -1)
    {
        close(prev_fd);
    }

    // Wait for all child processes
    for(i = 0; i < cmd_count; i++)
    {
        waitpid(pids[i], NULL, 0);
    }

    exit(0);
}
		

 