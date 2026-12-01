#include <math.h>
#include <stdio.h>

double faktoriyel(int k);
double kombinasyon(int n, int x);
double binom(int n, int x, double p);

// TABLOYU CIZDIR

int main(void)
{
    int n = 10;
    int x = 0;
    double p = 0.2;
    double toplam = 0;
    double sonuc;

    for (x = 0; x <= n; x++)
    {
        sonuc = binom(n, x, p);
        toplam += sonuc;
        printf("Sonuc: %.18lf\n", sonuc);
    }

    printf("Toplam: %.18lf\n", toplam);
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