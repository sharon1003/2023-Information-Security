#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<signal.h>

void sig_handler(int signum)
{
	exit(0);
}

int main() {

    pid_t pid = fork();
    if (pid < 0)
    {
        fprintf(stderr, "Fork failed.\n");
        exit(EXIT_FAILURE);
    }

    if (pid > 0)
    {
        exit(EXIT_SUCCESS);
    }

    if (setsid() < 0)
    {
        exit(EXIT_FAILURE);
    }

    signal(SIGTERM, sig_handler);

    char last_line[256] = {0};
    int user_flag = 0;
    while(1) 
    {
        FILE *fp = fopen("/var/log/auth.log", "r");
        if (fp == NULL)
        {
          fprintf(stderr, "Failed to open /var/log/auth.log.\n");
          exit(EXIT_FAILURE);
        }

        fseek(fp, -2, SEEK_END);  // 將文件指針移至文件的末尾

        // 查找最後一個換行字符
        char ch;
        while (ftell(fp) > 0)
         {
            ch = fgetc(fp);
            // printf("%c", ch);
            if (ch == '\n') 
                break;
            fseek(fp, -2, SEEK_CUR);  // 向後移動一個字符（不包括剛讀取的字符）
        }

        char buffer[256];  // 根據您實際需要，可能需要調整緩衝區的大小
        fgets(buffer, sizeof(buffer), fp);  // 讀取最後一行

        fclose(fp);
	if (strstr(buffer, "session opened for user") == NULL)
		user_flag++;
	if (user_flag == 0 && (strstr(buffer, "session opened for user") != NULL))
	{
	    user_flag++;
	    continue;
	}	
        if (strcmp(last_line, buffer) != 0)
        {
           strcpy(last_line, buffer);
	   //printf("%s", last_line);
	   // printf("%s", buffer);
           if (strstr(buffer, "session opened for user") != NULL)
           {
	        //system("/usr/bin/wall 'New user has logged in.'");
               printf("New user comes in!!\n");
	       user_flag++;
               sleep(1);
           }
        }
 
        sleep(5);
    }
    return 0;
}
