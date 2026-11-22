#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

const int MAX_N = 1000;
const short MAX_I = 18;

double fctr(double n)

{
    double prsv = 1;

    for(double k=1; k<n+1.0; k++)
    {
        prsv *= k;
    }
    return prsv;
}

double sin_tl(double *x, short *n, double *acc)
{
    // повысим точность вычисления
    if (*x > 2*M_PI)
    {
        *x = *x - floor((*x/(2*M_PI)))*2*M_PI;
    }
    else if (*x < -2*M_PI)
    {
        *x = *x + floor((*x/(2*M_PI)))*2*M_PI;
    }

    // определяем точность для пользователя

    short *i = malloc(sizeof(short));

    *i = 0;

    while (fctr((double)(*i + 1)) < 1.0 / *acc && *i < MAX_I)
    {
        (*i)++;
    }

    *n = *n > *i ? *i : *n;
    *n = *n > MAX_N ? MAX_N : *n;


    // // функция тейлора для синуса
    double sin_tl = 0.0;

    for (double k=0; k<*n; k++)
    {
        // ряд тейлора для синуса
        sin_tl += pow(-1, k) * pow(*x, 2*k+1) / fctr(2*k+1);
    }

    free(i);

    return sin_tl;

}

int main()
{
    double *x = malloc(sizeof(double));
    short *n = malloc(sizeof(short));
    double *acc = malloc(sizeof(double));

    *x = 3.2;
    *n = 13;
    *acc = 0.000001;

    double res = sin_tl(x, n, acc);

    printf("%f", res);

    free(x);
    free(n);
    free(acc);
    

    return 0;
}