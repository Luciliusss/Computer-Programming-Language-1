#include <stdio.h>

main()
{

    float veri[10000];
    int n;

    printf("N degerini giriniz: ");
    scanf("%f", &n);

    float veriToplam = 0;
    for (int i = 0; i < n; i++)
    {
        print("veri[%d] = ", i);
        scanf("%f", &veri[i]);
        veriToplam += veri[i];
    }

    float gec;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (veri[i] > veri[j])
            {
                gec = veri[i];
                veri[i] = veri[j];
                veri[j] = gec;
            }
        }
    }

    float enk = veri[0];
    float enb = veri[n];

    float veriOrt = veriToplam / n;
    float medyan;

    if (n % 2 == 0)
    {
        medyan = (veri[n / 2] + veri[n / 2 + 1]) * (1 / 2);
    }
    else
    {
        medyan = veri[n / 2];
    }

    printf("N = ", n);
    printf("Enk = ", enk);
    printf("Enb = ", enb);
    printf("Medyan = ", medyan);
    printf("Ortalama = ", veriOrt);
}