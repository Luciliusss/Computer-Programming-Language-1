#include <stdio.h>

main()
{

    float x[10000];

    x[1] = 1;
    x[2] = 1;

    int n;

    printf("n :");
    scanf("%f", &n);

    for (int i = 3; i <= n; i++)
    {
        x[i] = 3 * x[n - 1] - x[n - 2];
    }

    printf("x[%d] = %f", n, x[n]);
}