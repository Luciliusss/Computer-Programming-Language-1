#include <stdio.h>

float veri[1000];

void oku(int n);

int main(void)
{
    int n;

    printf("n= ");
    scanf("%d", &n);

    oku(n);

    int t = 0;

    for (int i = 0; i < n; i++)
    {
        t = t + veri[i];
    }

    float ort = t / n;
    printf("Ortalama = %f", ort);
}

void oku(int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("X[%d] =", i);
        scanf("%f", &veri[i]);
    }
}
