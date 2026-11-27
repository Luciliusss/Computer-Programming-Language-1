#include <stdio.h>

main()
{

    float vize[40];
    float final[40];
    int n = 40;

    for (int i = 0; i < 40; i++)
    {
        printf("%d. Vize notlarini giriniz : ", i + 1);
        scanf("%f", &vize);
        printf("%d. Final notlarini giriniz", i + 1);
        scanf("%f", &final);
    }

    float vizeToplam = 0;
    for (int i = 0; i < 40; i++)
    {
        vizeToplam += vize[i];
    }

    float vizeOrt = vizeToplam / n;

    float vBfVToplam = 0;
    float byksyc = 0;

    for (int i = 0; i < 40; i++)
    {
        if (final[i] > vizeOrt)
        {
            vBfVToplam += vize[i];
            byksyc++;
        }
    }

    float vBfVOrt = vBfVToplam / byksyc;

    printf("vBfVOrt = %.2f", vBfVOrt);
}