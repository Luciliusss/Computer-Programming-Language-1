#include <stdio.h>

main()
{
    // SORU 1


    float x[1000];
    int k = 0;

    printf("Deger giriniz: ");
    scanf("%d", &k);

    x[1] = 1;
    x[2] = 1;

    for (int i = 3; i <= k; i++)
    {
        x[i] = 3 * x[i - 1] - x[i - 2];
    }

    printf("x[%d] = %.f", k, x[k]);
}