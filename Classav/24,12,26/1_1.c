#include <stdio.h>

float iz(float mat[][100], int n);

int main(void)
{
    float x[100][100];
    float tx[100][100];

    float t1;
    float t2;

    int n;
    printf("n=");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("x[%d][%d]= ", i, j);
            scanf("%f", &x[i][j]);
            tx[j][i] = x[i][j];
        }
    }

    t1 = iz(x, n);
    t2 = iz(tx, n);
    printf("Matrisin izi = %f\nTranpoze izi = %f", t1, t2);

    return 0;
}

float iz(float mat[][100], int n)
{
    float t = 0;

    for (int i = 1; i <= n; i++)
    {
        t += mat[i][i];
    }

    return t;
}

/*
CALISIYOR MU DENE IZ FONKSIYOUNUN ICINE YAZILACAK
if (k = 1)
{
    float kosegenToplam = 0;
    for (int i = 0; i < n; i++)
    {
        kosegenToplam += mat[i][i];
    }
    return kosegenToplam;
}
else if (k = 2)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; i++)
        {

        }
    }

    float kosegenToplam = 0;
    for (int i = 0; i < n; i++)
    {
        kosegenToplam += tmat[i][i];
    }
    return kosegenToplam;
}
 */