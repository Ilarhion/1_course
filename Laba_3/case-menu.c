#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#define N 6
#define koren -2.1179
char menu[N][40] = {
"Information about the task",
"Set the limits of integration",
"Number of devisions",
"Area calculation",
"Definition of errors",
"Exit"
};
int ch;
int punkt=0;
double h, a=koren, b=10, PS=5220.1802;
double sum;
int n=10;

int valid_endptr(const char* buffer, const char* endptr){
    if (endptr == buffer) {
        return 0;
    }
    while (*endptr == ' ' || *endptr == '\t' || *endptr == '\n' || *endptr == '\r') {
        endptr++;
    }
    return *endptr == '\0';
}

double vvodDouble() {//Функция ввода и проверки вещественного числа
    char buffer[101];//Буфер для вводимой пользователем строки
    char* endptr;//Указатель на символьный тип
	int k;//Переменная для кода проверки правильности введенных данных
    while (1) {

        fgets(buffer, sizeof(buffer), stdin);//получаем строку
        double val = strtod(buffer, &endptr);//преобразуем строку в число вещественного типа
		k=valid_endptr(buffer,endptr);//Проверяем, положение указателя
        if(!k || val>100000 || val<-100000){//Проверяем правильность ввода
            printf("Error! Invalid input!\n");
        }
        else { return val; }
    }
}
void Task() //Вывод задания
{
	system("cls");
	printf("%s\n", "Information about the task");
	printf("%s\n", " 1) Implement a program for calculating the area of figure bounded by a curve 2x ^ 3 + (0)x ^ 2 + (0)x + (19) and the OX axis");
	printf("%s\n", " 2) The calculation of the definite integral must be performed numerically using the left-rectangle method");
	printf("%s\n", " 3) Integration limits are entered by the user");
	printf("%s\n", " 4) User interaction must be done using case-menu");
	printf("%s", "Press <Enter> to continue...");
	while(getch()!=13);//Enter
}
void SetLimits(double* x,double* y) //Установка пределов интегрирования
{
    system("cls");
    printf("|| Current lower limit (a): %lf || ", *x);
    printf("|| Current upper limit (b): %lf ||\n", *y);
    printf("!--> Please enter numbers(a,b) < 10^5 <--!\n");
    printf("Set the limits of integration (a < b):\n");
    do {
            *x = vvodDouble();
            *y = vvodDouble();
        
        if (*x >= *y) {
            printf("\nError: Lower limit (a) must be strictly less than upper limit (b)!\n\n");
        }
	} while (*x >= *y);
	printf("%s\n %s","Successful!", "Press <Enter> to continue...");
	do {
		ch = getch();
	} while (ch != 13);
}
void Step(int* k) {// Ввод количества делений
    char buffer[101];
    char* endptr;
    int val;
	int j;
    system("cls");
    printf("Number of divisions.\n");
    printf("!--> Please enter the number 0 < n <10^5  <--!\n");
    printf("Please enter the  integer number of divisions(number bigger than 0: \n");
    while (1) {
        printf("-> Enter the number of divisions: ");
        fgets(buffer, sizeof(buffer), stdin)//Вводим строку
        val = strtol(buffer, &endptr, 10);//Преобразуем в целочисленный тип данных
        j=valid_endptr(buffer,endptr);//Проверяем положение указателя
        if (!j || val>100000 || val <=0) {//Проверка правильности ввода
            printf("Error! Please enter the valid integer number.\n"); 
                                                                      
        }
        else {
            *k = val; break;
        }
    }
    printf("Successful! Press <Enter> to continue...");
    do {
        ch = getch();
    } while (ch != 13);
}
double CalculateArea(double x0,double limb,int k) {//Расчет площади по методу левых прямоугольников
    sum = 0; double y0,x1;
    int i = 0;
    h = (limb - x0) / k;
    
    for (i; i < n; i++) {
        x1 = x0 + i * h;
        y0 = 2 * x1 * x1 * x1 + 19;
        if (y0 > 0) {
            sum += h * y0;
        }
    }
    if (sum <= 0) {
        printf("!!!!Area is 0 or negative. Change the number of divisions to increase accurace of the calculations\n or change the limits!!!\n");
    }
    return sum;
}
void Definition_Of_Errors(double lima,double limb) {//Нахождение абсолютной и относительной погрешностей
    double An, Otn,s0, s1=0.0, x;
    system("cls");
    PS = CalculateArea(lima,limb,n);
    sum = 0;
    s0 = PS;

    if (lima >= koren && limb >= koren) {
        s1 = ((limb * limb * limb * limb) / 2+19*limb) - ((lima * lima * lima * lima) / 2+19*lima);
    }
    else if (lima < koren && limb >= koren) {
        x= koren;
        s1 = ((limb * limb * limb * limb) / 2+19*limb) - ((x * x * x * x) / 2+19*x);
    }
    An = fabs(s1 - s0);
    if (s1 > 0) {
        Otn = fabs(An/ s1) * 100;
    }
    else {Otn = 0;}
    printf("Definitions of errors.\n");
    printf("|| Exact Area: %.4lf || Area: %.4lf ||\n",s1,s0);
    printf("|| Absolute error: %.4lf ||\n", An);
    printf("|| Relative error: %.2lf ||\n", Otn);
    printf("Press <Enter> to continue...");
    do {
        ch = getch();
    } while (ch != 13);
}
void menu_to_scr(const char points[][40], int col) {//Функция для вывода меню
    int i;
    for (i = 0; i < N; i++) {
        if (i == col) {
            printf("--> %s <--\n",points[i]);
        }
        else printf("%s\n",points[i]);
    }
}
int main() {
    do{
        system("cls");
        printf("|| Lower limit: %.4lf || Upper limit: %.4lf ||\n", a, b);
        printf("|| Number of divisions: %d || Root: %.4lf ||\n\n", n, koren);
        menu_to_scr(menu,punkt);
        ch = getch();
        if (ch == 0 || ch==224) {
            ch = getch();
            if (ch == 80) {//Стрелка Вниз
                punkt = (punkt + 1) % N;
                
            }
            else if (ch == 72) {//Стрелка Вверх
                punkt = (punkt - 1+N) % N;
                
                
            }
        }
            else if (ch == 13) {
                switch (punkt)
                {
                case 0:
                    Task();
                    break;
                case 1:
                    SetLimits(&a, &b);
                    break;
                case 2:
                    Step(&n);
                    break;
                case 3:
                    system("cls");
                    printf("Area calculation.\n");
                    printf("|| Numbers of divisions: %d ||\n", n);
                    PS=CalculateArea(a,b,n);
                    printf("|| Step: %.5lf ||\n", h);
                    printf("|| Area: %.4lf ||\n", PS);
                    printf("Press <Enter> to continue...");
                    do {
                        ch = getch();
                    } while (ch != 13);
                    break;
                
                case 4:
                    Definition_Of_Errors(a,b);
                    break;
                case 5:
                    ch = 27;
                    break;
                default:
                    system("cls");
                    printf("|| Lower limit: %.4lf || Upper limit: %.4lf ||\n", a, b);
                    printf("|| Number of divisions: %d || Root: %.4lf ||\n\n", n, koren);
                    menu_to_scr(menu,punkt);
                }
            }
        } while (ch != 27);
	return 0;
}
