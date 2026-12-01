#include <stdio.h>

double kombinasyon(int n, int x);

int main(void)
{

    int n;
    int x;

    printf("n: ");
    scanf("%d", &n);
    printf("x: ");
    scanf("%d", &x);

    double sonuc = kombinasyon(n, x);

    printf("Sonuc: %0.lf", sonuc);
}

double kombinasyon(int n, int x)
{
    double nSonuc = 1;
    double xSonuc = 1;
    double nxSonuc = 1;

    for (int i = 1; i < n; i++)
    {
        nSonuc *= i;
    }
    for (int i = 1; i < x; i++)
    {
        xSonuc *= i;
    }
    for (int i = 1; i < n - x; i++)
    {
        nxSonuc *= i;
    }

    double sonuc = (nSonuc) / (nxSonuc * xSonuc);
    return sonuc;
}