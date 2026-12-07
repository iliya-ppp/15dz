#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <locale.h>

void correct_string(char* s) 
{
    size_t r = 0;
    size_t w = 0;
    int prev_space = 0;

    while (s[r] != '\0') 
    {
        if (s[r] == ' ') 
        {
            if (!prev_space) 
            {
                s[w++] = ' ';
                prev_space = 1;
            }
        }
        else 
        {
            s[w++] = s[r];
            prev_space = 0;
        }
        r++;
    }
    s[w] = '\0';

    r = 0;
    w = 0;
    while (s[r] != '\0') 
    {
        if (s[r] == ' ' && (s[r + 1] == ',' || s[r + 1] == '.')) 
        {
            r++; 
            continue;
        }
        s[w++] = s[r++];
    }
    s[w] = '\0';

    for (size_t i = 0; s[i] != '\0'; i++) 
    {
        if (s[i] == '.' && s[i + 1] == ' ' && s[i + 2] != '\0') 
        {
            s[i + 2] = (char)toupper((unsigned char)s[i + 2]);
        }
    }
}

int main(void) 
{
    setlocale(LC_ALL, "RUS");
    char line[512];

    printf("Введите строку: ");
    if (fgets(line, sizeof line, stdin) != NULL) 
    {
        line[strcspn(line, "\n")] = '\0';
        correct_string(line);
        printf("Результат: %s\n", line);
    }

    return 0;
}