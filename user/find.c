#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "kernel/stat.h"


void 
find(char* path,char* target,int exec_status,char** new_argv){

    char buf[512];
    char* p;
    int fd;

    struct dirent de;
    struct stat st;

    if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "find : cannot open %s\n", path);
    return;
    }

    if(fstat(fd,&st) < 0){
        fprintf(2,"find : cannot stat %s \n",path);
        close(fd);
        return;
    }

    switch(st.type){
        case T_DEVICE:
        case T_FILE:
            if(exec_status != 0){
                char* name = path + strlen(path);
                while(name > path && *(name - 1) != '/') name--;

                if(strcmp(name,target) == 0){
                    int pid;
                    pid = fork();
                    if(pid == 0){
                        char **p = new_argv;
                        while(*p != 0) p++;
                        *p++ = path;
                        *p = 0;

                        exec(new_argv[0],new_argv);
                        exit(1);
                    }
                    else{
                        wait(0);
                    }
                }
            }
            else{
                char* name = path + strlen(path);
                while(name > path && *(name - 1) != '/') name--;
    
                if(strcmp(name,target) == 0){
                    printf("%s \n",path);
                }
            }
            break;

        case T_DIR:
            if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)){ //(path + "/" + filename + "\0") -> should be less than the buffer we are using to print the file
            printf("ls: path too long\n");
            break;
            }
            
            strcpy(buf,path);
            p = buf + strlen(buf);
            *p = '/';
            p++;
            while(read(fd,&de,sizeof(de)) == sizeof(de)){
                if(strcmp(de.name,".") == 0 || strcmp(de.name,"..") == 0) continue;
                if(de.inum == 0) continue;
                memmove(p,de.name,DIRSIZ);
                p[DIRSIZ] = 0;
                find(buf,target,exec_status,new_argv);
            }
            break;
    }
    close(fd);
}

int
main(int argc, char** argv){
    // basically the input format is find (path) [filename] and we have to find that file recursively in every descent from that path

    if(argc < 2){
        fprintf(2,"error usage : find [path] [file]");
        exit(1);
    }

    int exec_status = 0;
    for(int i = 0; i < argc; ++i){
        if(strcmp(argv[i],"-exec") == 0){
            exec_status = i; //Exec status stores the index after which we have the commands
                            // so we can allocate a char** later inside the function or...
        }
    }



    if(argc == 2){
        find(".",argv[1],0,argv);
    }
    else if(exec_status != 0){
        int sz = argc - exec_status - 1;
        char** new_argv = malloc((sz + 2)* sizeof(char *)); // 1 space for path of file found, one to NULL term..
        for(int i = 0 ;i < sz ;++i){
            new_argv[i] = malloc(strlen(argv[exec_status + 1 + i]) + 1);
            strcpy(new_argv[i],argv[exec_status + i + 1]);
        }
        new_argv[sz] = 0;

        find(argv[1],argv[2],exec_status,new_argv);
    }
    else{
        find(argv[1],argv[2],0,argv);
    }

    exit(0);
}

// constructing a working understanding of how to open directories

// okay so get a fd to point to the path
// then feed the path to fstat and copy it into a stat struct
// stat struct 

// struct stat {
//  int dev;     // File system's disk device
//  uint ino;    // Inode number
//  short type;  // Type of file
//  short nlink; // Number of links to file
//  uint64 size; // Size of file in bytes
//};


// then if the file is a file, simply print the file
// if its a directory first we append the name of the
// directory into the buffer, fetch the stat using the new found path
// use the stat to print the metadata and use the fmt function to print
// the directory name and not the path

