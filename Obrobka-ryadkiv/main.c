#include <stdio.h>
#include <string.h>

int main()
{
    char text[513];
    char *words[256];
    char delim[] = " ,.!?;:\t\r\n";
    int count[256] = {0};
    int n = 0;

    printf("Варіант 10. Обробка рядків\n");
    printf("Введіть рядок:\n");

    if (fgets(text, sizeof(text), stdin) == NULL)
        return 1;

    if (strlen(text) > 511 && text[511] != '\n')
    {
        printf("Рядок задовгий. Максимум 511 байтів.\n");
        return 1;
    }

    char *word = strtok(text, delim);

    while (word != NULL)
    {
        words[n] = word;
        n++;
        word = strtok(NULL, delim);
    }

    printf("Масив слів (%d):\n", n);

    for (int i = 0; i < n; i++)
    {
        printf("[%s] ", words[i]);

        int j = 0;

        while (j < i && strcmp(words[j], words[i]) != 0)
            j++;

        count[j]++;
    }

    printf("\nЧастота повторення слів:\n");

    for (int i = 0; i < n; i++)
    {
        if (count[i] > 0)
            printf("%s - %d\n", words[i], count[i]);
    }

    return 0;
}