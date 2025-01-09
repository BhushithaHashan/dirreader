#include "../include/char_util.h"
#include <unistd.h>
#include <sys/syscall.h>
#include <fcntl.h>


struct linux_dirent64 {
    unsigned long  d_ino;     /* 64-bit Inode number */
    long           d_off;     /* 64-bit Offset to next dirent */
    unsigned short d_reclen;  /* Length of this entire record */
    unsigned char  d_type;    /* File type */
    char           d_name[];  /* Filename (null-terminated) */
};


int main(int argc,char **argv,char **envp){
    int flag_a,flag_s,flag_p;
    flag_a = 1;
    flag_s = 2;
    flag_p = 4;
    int flagStat = 0;
    unsigned int fd;
    char *path;
    if (argc == 1)
    {   //take the current wrking dir if theres no args passed in
        path = ".";  
    }else{
        for (int i = 1; i < argc; i++)
        {
            if (argv[i][0]=='-')
            {
                for (int j = 1; argv[i][j]!='\0'; j++)
                {
                    switch (argv[i][j]) {
                        case 'a':
                            flagStat += flag_a;
                            break;
                        case 's':
                            flagStat += flag_s;
                            break;
                        case 'p':
                            flagStat += flag_p;
                            break;
                        default:
                            break;
                    }
                }
                
            }else{
                path = argv[i];;
            }
              
        }
        
    }
    char flagbuff[13];
    int flgstat = int_to_char(flagbuff,flagStat);
    print_str(STDOUT_FILENO,flagbuff);
    fd = syscall(SYS_open,path,O_RDONLY|__O_DIRECTORY);
    if (fd<0)       
    {
        // syscall(SYS_write,STDERR_FILENO,"error occured while openning directory!!\n",42);
        if (fd==-13)
        {
            print_str(STDERR_FILENO,"Error Occured while opening directory\nerr:Permission Denied\n");
        }
        if (fd==-2)
        {
            print_str(STDERR_FILENO,"Error Occured while openning directory\nerr:Directory does not exist\n");
        }else{
            print_str(STDERR_FILENO,"Error Occured while openning directory\n");
        }
    }
    // syscall(SYS_write,STDOUT_FILENO,"directory opened successfully!!\n",33);
    print_str(STDOUT_FILENO,"directory opened successfully!!\n");
    char intBuf[13];
    // int count =int_to_char(intBuf,fd);
    int count;
    // syscall(SYS_write,STDOUT_FILENO,intBuf,count);
    // syscall(SYS_write,STDOUT_FILENO,":fd of the opened dir\n",23);
    char *titleOne = "fileName";
    char *titleTwo = "fileType";
    char *titleThree = "size[kb]";
    char *titleFour = "permission";
    //column title list(title row)
    char *title[4];
    title[0] = titleOne;
    title[1] = titleTwo;
    //count of char lengths of each coumn
    int colLineCount[4];
    colLineCount[0] = 24;
    colLineCount[1] = 10;
    //counter for columns
    int colCount = 2;
    int showHiddenFlag = 0;
    if (flagStat & 1)
    {
        showHiddenFlag = 1;
        print_str(STDOUT_FILENO,"hiddenflag enc");
    }
    if (flagStat & 2)
    {
        colCount++;
        title[colCount] = titleThree;
        colLineCount[2] = 24;
        print_str(STDOUT_FILENO,"size flag enc");
    }
    if (flagStat & 4)   
    {
        colCount++;
        title[colCount] = titleFour;
        colLineCount[2] = 28;
        print_str(STDOUT_FILENO,"permission flag enc");
        
    }
    
    
    
    // switch (flagStat)
    // {
    // case 1:
    //     showHiddenFlag = 1;
    //     break;
    // case 2:
    //     colCount++;
    //     title[2] = titleThree;
    //     colLineCount[2] = 24;
    //     break;
    // case 3:
    //     showHiddenFlag = 1;
    //     colCount++;
    //     title[2] = titleThree;
    //     colLineCount[2] = 24;
    //     break;
    // case 4:
    //     colCount++;
    //     title[2] = titleFour;
    //     colLineCount[2] = 28;
    //     break;
    // case 5:
    //     colCount++;
    //     showHiddenFlag = 1;
    //     title[2] = titleFour;
    //     colLineCount[2] = 28;
    //     break;
    // case 6:
    //     title[2] = titleThree;
    //     colLineCount[2] = 24;
    //     title[3] = titleFour;
    //     colLineCount[2] = 28;
    //     count+=2;
    // case 7:
    //     showHiddenFlag = 1;
    //     title[2] = titleThree;
    //     colLineCount[2] = 24;
    //     title[3] = titleFour;
    //     colLineCount[2] = 28;
    //     count+=3;
    // default:
    //     break;
    // }
    char buff[1024];
    int readDirstat;
    // while((readDirstat=syscall(SYS_getdents64,fd,buff,1024))>0){

    // }
    readDirstat = syscall(SYS_getdents64,fd,buff,1024);
    count = int_to_char(intBuf,readDirstat);
    // syscall(SYS_write,STDOUT_FILENO,intBuf,count);
    // syscall(SYS_write,STDOUT_FILENO,"\n",2);
    struct linux_dirent64 *id = (struct linux_dirent64 *)buff;
    char *dirPtr = buff;
    long rposition = 0;
    
    print_row(STDOUT_FILENO,title,colLineCount,2);
    print_newLine();
    while(rposition<readDirstat){
        char *fileName = id->d_name;
        char fileTypeVal = id->d_type;
        char *fileTypeName;
        // syscall(SYS_write,STDOUT_FILENO,fileName,calc_char_count(fileName));
        // syscall(SYS_write,STDOUT_FILENO,"\t",2);
        if (fileTypeVal == 4)
        {
            // syscall(SYS_write,STDOUT_FILENO,"[dir]",6);
            fileTypeName = "[dir]";

        }else if (fileTypeVal == 8)
        {
            // syscall(SYS_write,STDOUT_FILENO,"[file]",7);
            fileTypeName = "[file]";
            
        }
        char *row[2] = {fileName,fileTypeName};
        print_row(STDOUT_FILENO,row,colLineCount,2);
        // syscall(SYS_write,STDOUT_FILENO,"\n",2);
        dirPtr += id->d_reclen;
        rposition += id->d_reclen;
        id = (struct linux_dirent64 *)dirPtr;
    }
    

}

