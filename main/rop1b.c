/*
 * rop1b.c - ROP chaining lab, part 2: call functions that take arguments
 *
 * Same bug as rop1a.c. This time rop2() takes one argument and rop3() takes two,
 * so the payload must also put the arguments on the stack and clean them up
 * with "pop; ret" gadgets.
 *
 * Build: gcc -m32 -fno-stack-protector -z execstack rop1b.c -o rop1b
 */
#include <stdio.h>
#include <string.h>

void rop1()
{
    printf("ROP 1!\n");
}

void rop2(int a)
{
    printf("ROP 2: %x!\n", a);
}

void rop3(int a, int b)
{
    printf("ROP 3: %x, %x!\n", a, b);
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
