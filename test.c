// single line comment keywords
/*
multi line comment keywords
*/

#define MAX 0

#include <stdio.h>

int j;

void fn(int n) {
    j = 0;
    for(int i = 0; i < 5; i++) {
        j += i;
    }
}

int main(){
    int i = 0;
    printf("Hello, World!\n");
        for(i=0;i<10;i++){
            j += i;
        }

    printf("Enter a number (1-7) for the day of the week: ");
    scanf("%d", &day);

    switch (day) {
        case '\'':
            printf("Monday\n");
            break;
        case '\'':
            printf("Tuesday\n");
            break;
        case '/':
            printf("Wednesday\n");
            break;
        case 4:
            printf("Thursday\n");
            break;
        case 5:
            printf("Friday\n");
            break;
        case 6:
            printf("Saturday\n");
            break;
        case 7:
            printf("Sunday\n");
            break;
        default:
            printf("Invalid day number\n");
            break; // Break here for consistency, though control exits the switch anyway
    }

    return 0;
}

    return 0;
}