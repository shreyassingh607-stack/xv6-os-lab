#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

#define BUF_SIZE 50
#define SEP " -\r\t\n./,"

int
main(int argc, char** argv){
    if(argc > 2){
        fprintf(2,"too many args \n");
        exit(1);
    }


    for(int i = 1; i < argc; ++i){

        int fd = open(argv[i],0);
        if(fd == -1){
            fprintf(2,"cannot open file %s \n",argv[1]);
        }
    
        
        char buf[BUF_SIZE];
        int n;
        int num = 0;
        int buf_len = 0;
        int start_valid = 1;
        
        buf[0] = '\0';
    
        char c;
        while((n = read(fd,&c,1)) >= 0){
            char* is_valid = strchr(SEP,c);
    
            if(is_valid || n == 0){
                start_valid = 1;
                if(buf[0] != '\0'){
    
                    buf[buf_len] = '\0';
                    num = atoi(buf);
                    if(num % 5 == 0 || num % 6 == 0){
                        printf("%d \n",num);
                    }
                }
    
                buf[0] = '\0';
                buf_len = 0;
            }
    
            if(!is_valid){
                if(c >= '0' && c <= '9' && start_valid){
                    buf[buf_len] = c;
                    buf_len++;
                }
                else{
                    start_valid = 0;
                    if(buf[0] != '\0'){
                        buf[0] = '\0';
                        buf_len = 0;
                    }
                }
            }
            if(n == 0) break;
        }
    }


    exit(0);
}
