#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int readLine(char *s)
{
    if (!fgets(s, 256, stdin))
        return 0;

    size_t n = strcspn(s, "\n");

    if (s[n] == '\0')
    {
        int c = getchar();

        if (c != '\n' && c != EOF)
            return 0;
    }

    s[n] = '\0';

    if (n && s[n - 1] == '\r')
        s[n - 1] = '\0';

    for (int i = 0; s[i]; i++)
    {
        if ((unsigned char)s[i] > 127)
            return 0;
    }

    return 1;
}

int letter(char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z');
}

void filter(char *s, long k)
{
    int i = 0;
    int j = 0;

    while (s[i])
    {
        if (!letter(s[i]))
        {
            s[j++] = s[i++];
            continue;
        }

        int start = i;

        while (letter(s[i]))
            i++;

        if (i - start >= k)
        {
            while (start < i)
                s[j++] = s[start++];
        }
    }

    s[j] = '\0';
}

int main()
{
    char text[256];
    char line[256];
    char *end;

    printf("Введіть рядок ASCII:\n");

    if (!readLine(text))
    {
        printf("Помилка: потрібен рядок ASCII до 255 байтів.\n");
        return 1;
    }

    printf("Введіть k:\n");

    if (!readLine(line))
    {
        printf("Помилка введення k.\n");
        return 1;
    }

    errno = 0;

    long k = strtol(line, &end, 10);

    if (errno || k < 1 || end[strspn(end, " \t")])
    {
        printf("Помилка: k має бути цілим числом від 1.\n");
        return 1;
    }

    filter(text, k);

    if (text[strspn(text, " \t")] == '\0')
        printf("Рядок порожній.\n");
    else
        printf("Результат: %s\n", text);

    return 0;
}