// ornek soru en kucugu bulan c programini kodla

// en kucugu geri ceviren fonksiyon yardimi ile
// n sayinin n kucugunu bulan c programini kodlayiniz

#include <stdio.h>

int n;
float x[100];
float ek();

// sorunun cevap kismi
int main(void)
{
    printf("n=");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("x[%d]", i + 1);
        scanf("%f", &x[i + 1]);
    }

    float enk = ek();

    printf("En kucuk = %.2f", enk);

    return 0;
}

// soruda verilen fonksiyon
float ek()
{
    float a;
    a = x[1];

    for (int i = 2; i <= n; i++)
    {
        if (x[i] < a)
        {
            a = x[i];
        }
    }

    return a;
}
