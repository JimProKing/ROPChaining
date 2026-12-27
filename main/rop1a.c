/*
 * rop1a.c - ROP chaining lab, part 1: call three functions that take no arguments
 *
 * vulnerable() copies its argument into a 100-byte stack buffer without checking the length.
 * rop1(), rop2() and rop3() are never called when the program runs normally.
 *
 * Build: gcc -m32 -fno-stack-protector -z execstack rop1a.c -o rop1a
 */
#include <stdio.h>
#include <string.h>

void rop1()
{
    printf("ROP 1!\n");
}

void rop2()
{
    printf("ROP 2!\n");
}

void rop3()
{
    printf("ROP 3!\n");
}

void vulnerable(char* string)
{
    char buffer[100];
    strcpy(buffer, string);
}

int main(int argc, char** argv)
{
    vulnerable(argv[1]);
    return 0;
}
