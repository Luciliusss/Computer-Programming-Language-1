#include <stdio.h>

void okumat(float x[][100]);
void yazmat(float x[][100]);
void transpoz(float x[][100]);

int n = 3;
int m = 2;
int gec;

int main(void)
{
    float veri[1000][100];
    okumat(veri);
    yazmat(veri);

    transpoz(veri);
    printf("\nTranspoz:\n");
    yazmat(veri);

    return 0;
}

void transpoz(float x[][100])
{
    float y[100][100];

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            y[j][i] = x[i][j];
        }
    }

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            x[i][j] = y[i][j];
        }
    }

    gec = n;
    n = m;
    m = gec;
}

void okumat(float x[][100])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("x[%d][%d]= ", i + 1, j + 1);
            scanf("%f", &x[i][j]);
        }
    }
}

void yazmat(float x[][100])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("%10.2f ", x[i][j]);
        }
        printf("\n");
    }
}
