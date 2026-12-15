#include <stdio.h>

void okumat(float x[][100]);
void yazmat(float x[][100]);

int n = 4;
int m = 2;

int main(void)
{
    float veri[1000][100];
    okumat(veri);
    yazmat(veri);

    return 0;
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
            printf("%10.2f", x[i][j]);
        }
        printf("\n");
    }
}
