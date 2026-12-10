#include <stdio.h>

void sirala(float x[1000], int k);

int n;
int k;

int main(void)
{
    float veri[1000];

    printf("n= ");
    scanf("%d", &n);
    printf("k= ");
    scanf("%d", &k);

    for (int i = 0; i < n; i++)
    {
        printf("n[%d]= ", i + 1);
        scanf("%f", &veri[i]);
    }

    sirala(veri, k);

    for (int i = 0; i < n; i++)
    {
        printf("x[%d]=%.2f\n", i + 1, veri[i]);
    }
}

void sirala(float x[1000], int k)
{
    float gec;

    if (k == 1)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (x[i] < x[j])
                {
                    gec = x[i];
                    x[i] = x[j];
                    x[j] = gec;
                }
            }
        }
    }
    else if (k == 2)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (x[i] > x[j])
                {
                    gec = x[i];
                    x[i] = x[j];
                    x[j] = gec;
                }
            }
        }
    }
}
