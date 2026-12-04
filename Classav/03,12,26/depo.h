double faktor(int k);
double kombi(int n, int x);
double binom(int n, int x, double p);
void btablo1();
void btablo2(int x_bas, int x_bit);
void btablo3(int n, int x_bas, int x_bit);

void btablo4(int pFark, int n, int x_bas, int x_bit);

void btablo4(int pFark, int n, int x_bas, int x_bit)
{
    int i, x;
    float p, a;

    printf("x\\p|");
    for (i = 0; i <= pFark; i++)
    {
        p = (float)i / pFark;
        printf("%6.3f", p);
    }
    printf("\n----------------------------------------------------------------------\n");

    for (x = x_bas; x <= x_bit; x++)
    {
        printf("%-3d|", x);
        for (i = 0; i <= pFark; i++)
        {
            p = (float)i / pFark;
            a = binom(n, x, p);
            printf("%6.3f", a);
        }
        printf("\n");
    }
}

void btablo3(int n, int x_bas, int x_bit)
{
    int i, x;
    float p, a;
    printf("x\\p|");
    for (i = 0; i <= 10; i++)
    {
        p = (float)i / 10;
        printf("%6.3f", p);
    }
    printf("\n----------------------------------------------------------------------\n");

    for (x = x_bas; x <= x_bit; x++)
    {
        printf("%-3d|", x);
        for (i = 0; i <= 10; i++)
        {
            p = (float)i / 10;
            a = binom(n, x, p);
            printf("%6.3f", a);
        }
        printf("\n");
    }
}

void btablo2(int x_bas, int x_bit)
{
    int i, x, n;
    float p, a;
    printf("n:");
    scanf("%d", &n);

    printf("x\\p|");
    for (i = 0; i <= 10; i++)
    {
        p = (float)i / 10;
        printf("%6.3f", p);
    }
    printf("\n----------------------------------------------------------------------\n");

    for (x = x_bas; x <= x_bit; x++)
    {
        printf("%-3d|", x);
        for (i = 0; i <= 10; i++)
        {
            p = (float)i / 10;
            a = binom(n, x, p);
            printf("%6.3f", a);
        }
        printf("\n");
    }
}

void btablo1()
{
    int i, x, n;
    float p, a;
    printf("n:");
    scanf("%d", &n);

    printf("x\\p|");
    for (i = 0; i <= 10; i++)
    {
        p = (float)i / 10;
        printf("%6.3f", p);
    }
    printf("\n----------------------------------------------------------------------\n");

    for (x = 0; x <= n; x++)
    {
        printf("%-3d|", x);
        for (i = 0; i <= 10; i++)
        {
            p = (float)i / 10;
            a = binom(n, x, p);
            printf("%6.3f", a);
        }
        printf("\n");
    }
}

double binom(int n, int x, double p)
{
    return (kombi(n, x) * pow(p, x) * pow(1 - p, n - x));
}

double kombi(int n, int x)
{
    return (faktor(n) / (faktor(x) * faktor(n - x)));
}

double faktor(int k)
{
    double a = 1;
    int i;
    for (i = 1; i <= k; i++)
    {
        a = a * i;
    }
    return (a);
}
