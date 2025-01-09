#include "../include/char_util.h"
#include <sys/syscall.h>
#include <unistd.h>


void print_row(int fd, char *strings[], int widths[], int count) {
    for (int i = 0; i < count; i++) {
        char *s = strings[i];
        int target_w = widths[i];
        int actual_len = calc_char_count(s);
        if (target_w == 0) {
            //If width is 0, just print the string as is
            syscall(SYS_write,fd,s,actual_len);
        } 
        else if (target_w > 0) {
            if (actual_len >= target_w) {
                //If string is longer than width, 
                // truncate it to keep the table aligned
                syscall(SYS_write,fd,s,target_w);
            } else {
                //Print string, then fill remaining space
                syscall(SYS_write, fd, s, actual_len);
                int spaces_needed = target_w - actual_len;
                for (int j = 0; j < spaces_needed; j++) {
                    syscall(SYS_write,fd," ",1);
                }
            }
        }
    }
    syscall(SYS_write, fd, "\n", 1);
}

int calc_char_count(char *buff){
    int count = 0;
    while (*buff!='\0') 
    {
        buff++;
        count++;
    }
    return count;
    
}


int int_to_char(char *buff, int number) {
    unsigned long count = 0;
    int is_negative = 0;
    if (number == 0) {
        buff[0] = '0';
        buff[1] = '\0';
        return 1;
    }
    //Handle Negatives
    if (number < 0) {
        is_negative = 1;
        //Make the number positive. 
        //Using a long or unsigned here prevents overflow for -2147483648
        number = -number; 
    }
    //Calculate length
    int tmp_num = number;
    while (tmp_num > 0) {
        count++;
        tmp_num /= 10;
    }
    //Total length includes the '-' sign
    int total_len = count + (is_negative ? 1 : 0);
    buff[total_len] = '\0';
    int pos = total_len - 1;
    while (count > 0) {
        buff[pos] = (number % 10) + '0';
        number /= 10;
        pos--;
        count--;
    }
    if (is_negative) {
        buff[0] = '-';
    }
    return total_len;
}

void print_str(int fd,char *s){
    syscall(SYS_write,fd,s,calc_char_count(s));
    print_newLine();
}
void print_newLine(){
    syscall(SYS_write,STDOUT_FILENO,"\n",2);
}