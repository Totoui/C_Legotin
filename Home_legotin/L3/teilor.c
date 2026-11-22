#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const int MAX_N = 1000;
const short MAX_I = 18;
double arg, num, res, tl_res;
short nu, h, anw, b;
char choise, cg;


// structure of functions that we choose
typedef struct{
    char* namef;
    double (*elfunc)(double);
    double (*teilorfunc)(double, short, double, short);

}FuncTeil;



// factorial

double fctr(double n)
{
    double prsv = 1;

    for(double k=1; k<n+1.0; k++)
    {
        prsv *= k;
    }
    return prsv;
}


// our functions of teilor

double sin_tl(double x, short n, double acc, short ch)
{
    (void)ch;
    double x0 = 0;
    // повысим точность вычисления
    if (x > 2*M_PI)
    {
        x0 = x - floor((x/(2*M_PI)))*2*M_PI;
    }
    else if (x < -2*M_PI)
    {
        x0 = x + floor((x/(2*M_PI)))*2*M_PI;
    }

    // определяем точность для пользователя

    short i = 0;
    while (fctr((double)(i + 1)) < 1.0 / acc && i < MAX_I)
    {
        i++;
    }

    n = n > i ? i : n;
    n = n > MAX_N ? MAX_N : n;


    // функция тейлора для синуса
    double sin_tl = 0.0;

    for (double k=0; k<n; k++)
    {
        // ряд тейлора для синуса
        sin_tl += pow(-1, k) * pow(x0, 2*k+1) / fctr(2*k+1);
    }

    return sin_tl;

}

double cos_tl(double x, short n, double acc, short ch)
{
    (void)ch;
    double x0 =0;
    // повысим точность вычислений
    if (x > 2*M_PI)
    {
        x0 = x - floor((x/(2*M_PI)))*2*M_PI;
    }
    else if (x < -2*M_PI)
    {
        x0 = x + floor((x/(2*M_PI)))*2*M_PI;
    }

// определяем точность для пользователя

    short i = 0;
    while (fctr((double)(i + 1)) < 1.0 / acc && i < MAX_I)
    {
        i++;
    }

    n = n > i ? i : n;
    n = n > MAX_N ? MAX_N : n;


     // функция тейлора для косинуса

    double cos_tl = 1;
    for (short k=1; k<n; k++)
    {
        // ряд тейлора для косинуса
        cos_tl += pow(-1, k) * pow(x0, 2*k) / fctr(2*k);
    }

    return cos_tl;

}

double exp_tl(double x, short n, double acc, short ch)
{
    (void)ch;

    n = n > MAX_N ? MAX_N : n;
    
    // функция тейлора для экспоненты

    double exp_tl = 1.0;
    acc = acc > 1 ? acc : 1 / acc;

    for (short k=1; k<n; k++)
    {
        if (exp_tl > acc)
        {
            n = k;
            break;
        }
        else
        {
            exp_tl += pow(x, k) / fctr(k);
        }
        
        
    }
    
    return exp_tl;
}

double sinh_tl (double x, short n, double acc, short ch)
{
    (void)ch;

    n = n > MAX_N ? MAX_N : n;

    short i = 0;
    double x0 = 0.0;
    while (x0 < acc)
    {
        if (i % 2 == 0)
        {
            x0 = fabs((pow(3, (x/2) - pow(3, (-x/2)))) / fctr(2*i) * pow(x, 2*i));
        }
        else
        {
            x0 = fabs((pow(3, (x/2) + pow(3, (-x/2)))) / fctr(2*i+1) * pow(x, (2*i+1)));
        }
        i++;
    }

    n = n > 2*i ? ((i % 2)==0 ? 2*i : 2*i +1): n;
    
    // функция тейлора для экспоненты

    double sinh_tl = 0.0;


    for (short k=0; k<n; k++)
    {
        sinh_tl += (pow(x, (2*k+1)) / fctr(2*k+1));    
    }
    
    return sinh_tl;
}


FuncTeil tl_func[4] = {
        {"sin", sin, sin_tl},
        {"cos", cos, cos_tl},
        {"exp", exp, exp_tl},
        {"sh(x)", sinh, sinh_tl}
};


void module1(char)
{
    char *accur = NULL, c;
    short lens = 0;
    accur = (char*)malloc(sizeof(char));
    if (accur == NULL) {
        return;
    }

    printf("Accurce: ");
    while ((c = getchar()) != '\n' && c != EOF) {
        accur[lens] = (char)c;
        lens++;
        char *new_accur = (char*)realloc(accur, (size_t)lens + 1U);
        if (new_accur == NULL) {
            free(accur);
            return;
        }
        accur = new_accur;
    }
    accur[lens] = '\0';

    printf("Input argument x = ");
    scanf("%lf", &arg);

    printf("Number of tems n = ");
    scanf("%hd", &nu);

    printf("Input number of function: ");
    scanf("%hd", &anw);


    if (atof(accur) == 0)
    {
        b = atoi(accur);
        num = b;
    }
    else
        num = atof(accur);


    if (num > 1)
        h = lens - 2;
    else
        h = lens - 4;

    

    printf("----------\n");
    tl_res = tl_func[anw-1].teilorfunc(arg, nu, num, h);
    res = tl_func[anw-1].elfunc(arg);

    printf("%s(%f) = %.*f\n", tl_func[anw-1].namef, arg, h, res);
    printf("%s_tl(%f) = %.*f\n", tl_func[anw-1].namef, arg, h, tl_res);
    printf("%s(%f) - %s_tl(%f) = %.*f\n", tl_func[anw-1].namef, arg, tl_func[anw-1].namef, arg, h, res - tl_res);
    printf("Number of terms in the Taylor series: %d\n", nu);

    free(accur);
}

void module2(char)
{
    short nmax;
    double acc = 1e-12;
    (void)acc;

    printf("Input NMax: ");
    scanf("%hd", &nmax);

    printf("Input number of function: ");
    scanf("%hd", &anw);

    printf("Input argument x = ");
    scanf("%lf", &arg);

    nu = 1;
    h = 6;

    printf("Number |%s(%.3f)|%s_tl(%.3f)|  res-tl_res|\n", tl_func[anw-1].namef, arg, tl_func[anw-1].namef, arg);
    printf("------------------------------------------------\n");
    for (int i = 0; i < nmax; i++)
    {
        res = tl_func[anw-1].elfunc(arg);
        tl_res = tl_func[anw-1].teilorfunc(arg, i, 1e-12, h);
        printf("%+6d | %+.8f | %+.8f| %+.8f \n", i + 1, res, tl_res, res - tl_res);
    }
}


int main(void)
{
    const char *text =
        "--------------------------------------------------------------\n"
        "Program of counting the taylor lines.\n"
        "You can choose:.\n"
        "1 - sin;\n"
        "2 - cos;\n"
        "3 - exp;\n"
        "4 - sinh\n"
        "'When you start choosing function, you input number (1, 2, 3,4)'\n"
        "--------------------------------------------------------------";

    puts(text);

    printf("You want to start[Y/N]: ");
    scanf(" %c", &choise);
    if (choise == 'N' || choise == 'n')
    {
        return 0;
    }

    while (1)
    {
        printf("You want module you want to use[1/2]:");
        scanf(" %c", &cg);
        switch (cg)
        {
            case '1':
                module1(cg);
                break;
            case '2':
                module2(cg);
                break;
            default:
                printf("Error: module number must be 1 or 2.\n");
                break;
        }

        printf("You want to continue[Y/N]: ");
        scanf(" %c", &choise);
        if (choise == 'n' || choise == 'N')
        {
            return 0;
        }
    }

    return 0;
}