#include <stdio.h>


static int is_hex_digit(int c) 
{
    if (c >= '0' && c <= '9') {
        return 1;
    }
    if ((c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')) {
        return 1;
    }

    return 0;
}

static unsigned long htol(const char s[])
{
    unsigned long result = 0;
    int i = 0;

    if (s[i] == '0') {
        i++;
        if (s[i] == 'x' || s[i] == 'X') {
            i++;
        }
    }
    else {
        printf("Invalid characters!");
        return 0;
    }

    while (is_hex_digit(s[i])) {
        int digit_value = 0;

        if (s[i] >= '0' && s[i] <= '9') {
            digit_value = s[i] - '0';
        }
        else if (s[i] >= 'a' && s[i] <= 'f') {
            digit_value = s[i] - 'a' + 10;
        }
        else if (s[i] >= 'A' && s[i] <= 'F') {
            digit_value = s[i] - 'A' + 10;
        }
        result = result * 16 + digit_value;
        i++;
    }
    
    return result;
}


int main(void) 
{

    return 0;
}