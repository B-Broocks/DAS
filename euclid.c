#include<stdio.h> 

#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define MIN(a,b) ((a) < (b) ? (a) : (b))

long long power_modulo(long long basis, long long exp, long long mod) {
    long long res = 1;
    basis = basis % mod;
    while (exp > 0) {
        // Wenn exp ungerade ist, multipliziere basis mit dem Ergebnis
        if (exp % 2 == 1) {
            res = (res * basis) % mod;
        }
        // Exponent halbieren, Basis quadrieren
        exp = exp / 2;
        basis = (basis * basis) % mod;
    }
    return res;
}

int eea(int a, int b, int *s_ptr, int *t_ptr)
{   
    // a * x + b * y = gcd(a,b)
    int numerator = a;
    int divisor = b;
    if (divisor == 0){
        printf("No division with 0 allowed");
        *s_ptr = 1;
        *t_ptr = 0;
        return numerator;
    }
    if (numerator % divisor == 0){
        printf("The numbers are multiples, gcd =  %d\n", divisor);
        *s_ptr = 0;
        *t_ptr = 1;
        return divisor;
    }
    else{
    int s0 = 1;
    int s1 = 0;
    int t0 = 0;
    int t1 = 1;
        while (divisor != 0){
            int q = numerator / divisor;
            int temp = numerator % divisor;
            int s_neu = s0 - q * s1;
            int t_neu = t0 - q * t1;

            numerator = divisor;
            divisor = temp;
            s0 = s1; s1 = s_neu;
            t0 = t1; t1 = t_neu;

        }
    *s_ptr = s0;
    *t_ptr = t0;

    return numerator;
    }


}

int totient(int a){
    int result = a;
    for(int i = 2; i*i <= a; i++) {
        if (a % i == 0){
            result -= result/i;

            while (a % i== 0){
                a /= i;
            }
        }
    }
    if (a > 1){
        result -= result / a;
    }
    return result;
}

int main()
{
    for (int i = 0; i < 5; i++){
        int z1, z2, z3, s, t, gcd, result;
        printf("What do you want to calculate?\n 1. gcd\n 2. Bezout coefficients\n 3. modular inverse\n 4. euler's totient function\n 5: Fermat's Little Theorem\n");
        int auswahl;
        if (scanf("%d", &auswahl) != 1){
            printf("Auswahl ist nicht gültig");
            return 0;
        }
        switch (auswahl){
            case 1:
                printf("Numbers to calculate gcd:\n");
                if (scanf("%d %d", &z1, &z2) != 2) return 1;
                int a = MAX(z1, z2);
                int b = MIN(z1, z2);
                gcd = eea(a,b,&s, &t);
                printf("gcd = %d\n", gcd);
                break;
            case 2:
                printf("Numbers to calculate bezout coefficients:\n");
                if (scanf("%d %d", &z1, &z2) != 2) return 1;
                int c = MAX(z1, z2);
                int d = MIN(z1, z2);

                eea(c, d, &s, &t);
                printf("Bézout: %d * (%d) + %d * (%d)\n", c, s, d, t);
                printf("Bezout coefficients: s = %d, t = %d\n", s, t);

                break;
            case 3:
                printf("number for inverse and number for modulo:\n");
                if (scanf("%d %d", &z1, &z2) != 2) return 1;
                gcd = eea(z1, z2, &s, &t);
                //  zahl1 * x zahl2 * y = 1
                if (gcd != 1){
                    printf("There is no modular inverse, because gcd is %d\n", gcd);
                }
                else { 
                    int inverse = (s % z2 + z2) % z2;
                    printf("modular inverse of %d mod %d is %d\n", z1, z2, inverse);
                }
                break;
            case 4: 
                printf("enter the number for the totient function:\n");
                scanf("%d", &z1);
                result = totient(z1);
                printf("The result is %d\n",result);
                break;
            case 5:
                printf("enter base, exponent and modulo\n");
                scanf("%d %d %d", &z1, &z2, &z3);
                if(z1 == z3){
                    result = 0;
                    printf("The result is %d\n", result);
                }
                else{ 
                    int temp = z1 % z3;
                    gcd = eea(temp, z3, &s, &t);
                    if (gcd == 1){
                        int res = power_modulo(z1, z2, z3);
                        printf("The rest is %d\n",res);
                    }
                    
                }
                break;
            default:
                printf("Invalid selection\n");
                
        }

    }
    return 0;
}