#include <stdio.h>

float iz(int k);
float mat[100][100];
float tmat[100][100];
int n;

int main(void)
{

    float t1;
    float t2;

    printf("n=");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("x[%d][%d]= ", i, j);
            scanf("%f", &mat[i][j]);
            tmat[j][i] = mat[i][j];
        }
    }

    t1 = iz(1);
    t2 = iz(2);
    printf("Matrisin izi = %f\nTranpoze izi = %f", t1, t2);

    return 0;
}

float iz(int k)
{
    float t = 0;

    for (int i = 1; i <= n; i++)
    {
        if (k == 1)
        {
            t += mat[i][i];
        }
        else
        {
            t += tmat[i][i];
        }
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