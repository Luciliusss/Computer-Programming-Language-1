#include <stdio.h>
#include <math.h>
float binom(int n, int x, float p);

main()
{
    int i, x, n;
    float p, a;
    printf("n:");
    scanf("%d", &n);

    printf("x\\p|");
    for (i = 0; i <= 10; i++)
    {
        p = (float)i / 10;
        printf("%6.3f", p);
    }
    printf("\n----------------------------------------------------------------------\n");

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

float binom(int n, int x, float p)
{
    float f1, f2, f3, a;
    int i;
    f1 = 1;
    for (i = 1; i <= n; i++)
    {
        f1 = f1 * i;
    }
    f2 = 1;
    for (i = 1; i <= x; i++)
    {
        f2 = f2 * i;
    }
    f3 = 1;
    for (i = 1; i <= (n - x); i++)
    {
        f3 = f3 * i;
    }
    a = f1 / (f2 * f3) * pow(p, x) * pow(1 - p, n - x);
    return (a);
}
