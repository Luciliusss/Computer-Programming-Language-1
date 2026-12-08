#include <stdio.h>

void oku(int n, float veri[1000]);

int main(void)
{
    int n;
    float al[1000];

    printf("n= ");
    scanf("%d", &n);

    oku(n, al);

    int t = 0;

    for (int i = 0; i < n; i++)
    {
        t = t + al[i];
    }

    float ort = t / n;
    printf("Ortalama = %f", ort);
}

void oku(int n, float veri[1000])
{
    for (int i = 0; i < n; i++)
    {
        printf("X[%d] =", i);
        scanf("%f", &veri[i]);
    }
}
