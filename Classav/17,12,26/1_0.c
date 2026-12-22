#include <stdio.h>

void tmat(float x[][100], int n, int m);
float y[100][100];

// kullanicinin girdigi NxM lik matrisin transpozunu ekrana yazan c programinin kodlayini
int main(void)
{
    int n;
    int m;

    float x[100][100];

    printf("X[n] = ");
    scanf("%d", &n);
    printf("X[m] = ");
    scanf("%d", &m);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("x[%d][%d]= ", i + 1, j + 1);
            scanf("%f", &x[i][j]);
        }
    }

    tmat(x, n, m);

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%10.2f ", x[i][j]);
        }
        printf("\n");
    }

    printf("Transpos\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("%10.2f ", y[i][j]);
        }
        printf("\n");
    }
}

void tmat(float x[][100], int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            y[j][i] = x[i][j];
        }
    }
}
