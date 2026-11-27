#include <stdio.h>

int main()
{

    int x = 1001;
    int n = 0;
    int asal[10];

    while (n < 10)
    {
        int asalMi = 1;

        for (int i = 2; i < x; i++)
        {
            if (x % i == 0)
            {
                asalMi = 0;
            }
        }

        if (asalMi == 1)
        {
            asal[n] = x;
            n++;
        }
        x++;
    }

    float asalToplam = 0;

    for (int i = 0; i < 10; i++)
    {
        asalToplam += asal[i];
    }

    float asalOrt = asalToplam / n;

    printf("1000'den buyuk ilk 10 asal ortalamasi: %.2f", asalOrt);
}