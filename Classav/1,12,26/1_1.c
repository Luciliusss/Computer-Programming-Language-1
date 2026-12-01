#include <stdio.h>

double faktoriyel(int k);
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

    nSonuc = faktoriyel(n);
    xSonuc = faktoriyel(x);
    nxSonuc = faktoriyel(n - x);

    double sonuc = (nSonuc) / (nxSonuc * xSonuc);
    return sonuc;
}

double faktoriyel(int k)
{
    double sonuc = 1;
    for (int i = 1; i <= k; i++)
    {
        sonuc *= i;
    }
    return sonuc;
}