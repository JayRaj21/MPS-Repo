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
        key = tolower(getchar());
        system("/bin/stty cooked");

        printf("\r\nThe keyboard character is %c, hex value %x\r\n\n",key,key);

        if(key == '\x1b'){
            break;
        }

    }
}

