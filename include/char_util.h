#ifndef CHAR_UTIL_H
#define CHAR_UTIL_H

//converts int to str and returns the number of char in the str
int int_to_char(char *buff, int number);

//Calculates the length of a null-terminated string.
int calc_char_count(char *buff);

//write string to fd passed above
void print_str(int fd, char *s);
//str format print
void print_row(int fd, char *strings[], int widths[], int count);
void print_newLine();
#endif