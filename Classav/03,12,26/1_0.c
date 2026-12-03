#include <stdio.h>

int main(void)
{
    int i;
    int x;
    int n;
    float p;
    float a;

    printf("\n:");
    scanf("%d", &n);

    printf("x\\p|");

    for (i = 0; i <= 10; i++)
    {
        p = (float)i / 10;
        printf("%6.3f", p);
    }

    printf("\n--------------------------------------------");

    for (x = 0; x <= n; x++)
    {
        printf("%-3d|", x);

        for (i = 0; i <= 10; i++)
        {
            p = (float)i / 10;
            a = binom(n, x, p);
            printf("%6.3f", a);
        }

        printf("\n");
    }
}