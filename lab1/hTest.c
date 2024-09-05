#include<stdint.h>
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

char key;

int main(void)
{
    printf("\r\n\n");
    while(1)
    {
        //display this at the top of the screen, a basic UI, the rest should probably be done differently as well
        printf("Press ESC or ^[ to exit\r\n\n");

        system("/bin/stty raw");
        key = getchar();
        system("/bin/stty cooked");

        if(key > '\x1f'){
            printf("\r\nThe received value %x is %c\r\n\n",key,key);
        }else{
            printf("\r\nThe received value %x is non-printing ^%c \r\n\n",key,(key+'\x40'));
        }

        if(key == '\x1b'){
            break;
        }

    }
}

