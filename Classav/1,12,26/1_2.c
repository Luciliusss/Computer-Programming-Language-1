#include <math.h>
#include <stdio.h>

double faktoriyel(int k);
double kombinasyon(int n, int x);
double binom(int n, int x, double p);

int main(void)
{
    int n;
    int x;
    double p;

    printf("n: ");
    scanf("%d", &n);
    printf("x: ");
    scanf("%d", &x);
    printf("p: ");
    scanf("%lf", &p);

    double sonuc = binom(n, x, p);

    printf("Sonuc: %4.lf", sonuc)
}

double binom(int n, int x, double p)
{
    double sonuc;
    double komb = kombinasyon(n, x);

    sonuc = komb * pow(p, x) * pow((1 - p), n - x);
    return sonuc;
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