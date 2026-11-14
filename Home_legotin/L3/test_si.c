#include <stdio.h>
#include <string.h>
#include <math.h>



double fctr(double n)

{
    double prsv = 1;

    for(double k=1; k<n+1.0; k++)
    {
        prsv *= k;
    }
    return prsv;
}

int main()
{
    double x = 32;
    double acc = 10000000000000000;

    double sfctr(double n)
    {
        double prsv = 1;

        for(double k=1; k<n+1.0; k += 2)
        {
            prsv *= k;
        }
        return prsv;
    }
    

    short i = 0;
    double x0 = 0.0;
    while (x0 < acc)
    {
        if (i % 2 == 0)
        {
            x0 = fabs((pow(3, (x/2) - pow(3, (-x/2)))) / fctr(2*i) * pow(x, 2*i));
            printf("%f\n", x0);
        }
        else
        {
            x0 = fabs((pow(3, (x/2) + pow(3, (-x/2)))) / fctr(2*i+1) * pow(x, (2*i+1)));
            printf("%f\n", x0);
        }
        i++;
    }

    printf("%d", i);

    return 0;
}