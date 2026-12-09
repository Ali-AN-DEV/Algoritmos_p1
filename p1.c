#include <stdio.h>
#include <sys/time.h>
#include <math.h>


#define UMBRAL 500.0 //umbral de confianza
#define K_INICIAL 1000 //una potencia de 10 como primer k a probar


int fib1 (int n) {
    if (n < 2) {
        return n;
    } else {
        return fib1(n-1) + fib1(n-2);
    }
}

int fib2 (int n) {
    int i = 1; 
    int j = 0; 
    for (int k = 1; k <= n; k++) {
        j = i + j;
        i = j - i; 
    }
    return j; 
}

int fib3 (int n) {
    int i = 1; 
    int j = 0; 
    int k = 0; 
    int h = 1; 
    int t = 0; 

    while (n > 0) {
        if (n % 2 != 0){
            t = j*h; 
            j = i*h + j*k +t; 
            i = i*k + t; 
        }
        t = h*h; 
        h = 2*k*h + t; 
        k = k*k + t; 
        n = n / 2; 
    }

    return j; 
}

void test_ej2() {

    printf("+-------+------------+------------+------------+\n");
    printf("|   n   |    fib1    |    fib2    |    fib3    |\n");
    printf("+-------+------------+------------+------------+\n");

    for (int n = 0; n <= 20; n++) {
        printf("| %5d | %10d | %10d | %10d |\n",
               n, fib1(n), fib2(n), fib3(n));
    }

    printf("+-------+------------+------------+------------+\n");
}


//función del enunciado 
double microsegundos() {
    struct timeval t;
    if (gettimeofday(&t, NULL) < 0 )
        return 0.0;
    return (t.tv_usec + t.tv_sec * 1000000.0);
}



/* fib no modifica n, asi que basta repetir alg(n) K veces (promedio).
   Devuelve el tiempo en us; *k = 1 si es medicion directa, K si es promedio */
double medir_tiempo(int (*alg)(int), int n, int *k) {   //pasamos los algoritmos por puntero a función
    double ta, tb, t;
    int i, rep;
 
    ta = microsegundos();
    alg(n);
    tb = microsegundos();
    t = tb - ta;
    *k = 1;
    if (t < UMBRAL) {
        rep = K_INICIAL;
        do {
            ta = microsegundos();
            for (i = 0; i < rep; i++)
                alg(n);
            tb = microsegundos();
            t = tb - ta;
            if (t < UMBRAL)
                rep *= 10;
        } while (t < UMBRAL);
        *k = rep;
        t = t / rep;
    }
    return t;
}
 
/* Ej. 3: comparar tiempos de ejecucion */
void ej3() {
    int ns1[] = {2, 4, 8, 16, 32};
    int ns2[] = {1000, 10000, 100000, 1000000, 10000000};
    int i, k;
    double t;
 
    printf("\nEj3 - tiempos en microsegundos (* = promedio de K ejec.)\n");
    printf("\nfib1\n%10s%15s%10s\n", "n", "t(n)", "K");
    for (i = 0; i < 5; i++) {
        t = medir_tiempo(fib1, ns1[i], &k);
        printf("%10d%15.6f%c%9d\n", ns1[i], t, k > 1 ? '*' : ' ', k);
    }
    printf("\nfib2\n%10s%15s%10s\n", "n", "t(n)", "K");
    for (i = 0; i < 5; i++) {
        t = medir_tiempo(fib2, ns2[i], &k);
        printf("%10d%15.6f%c%9d\n", ns2[i], t, k > 1 ? '*' : ' ', k);
    }
    printf("\nfib3\n%10s%15s%10s\n", "n", "t(n)", "K");
    for (i = 0; i < 5; i++) {
        t = medir_tiempo(fib3, ns2[i], &k);
        printf("%10d%15.6f%c%9d\n", ns2[i], t, k > 1 ? '*' : ' ', k);
    }
}


//* Ej. 4: tabla de fib1 (cotas: subestimada, ajustada, sobrestimada) */
void ej4_fib1() {
    int ns[] = {2, 4, 8, 16, 32};
    int i, n, k;
    double t, phi;
 
    phi = (1 + sqrt(5)) / 2;
    printf("\nTabla 1: fib1 - cotas 1.1^n (sub), phi^n (aj), 2^n (sobre)\n");
    printf("%10s%15s%16s%16s%16s%9s\n",
           "n", "t(n)", "t/1.1^n", "t/phi^n", "t/2^n", "K");
    for (i = 0; i < 5; i++) {
        n = ns[i];
        t = medir_tiempo(fib1, n, &k);
        printf("%10d%15.6f%c%16.9f%16.9f%16.9f%9d\n", n, t,
               k > 1 ? '*' : ' ', t / pow(1.1, n), t / pow(phi, n),
               t / pow(2, n), k);
    }
}
 
void ej4_fib2() {
    int ns[] = {1000, 10000, 100000, 1000000, 10000000};
    int i, n, k;
    double t;
 
    printf("\nTabla 2: fib2 - cotas n^0.8 (sub), n (aj), n*log(n) (sobre)\n");
    printf("%10s%15s%16s%16s%16s%9s\n",
           "n", "t(n)", "t/n^0.8", "t/n", "t/(n*log(n))", "K");
    for (i = 0; i < 5; i++) {
        n = ns[i];
        t = medir_tiempo(fib2, n, &k);
        printf("%10d%15.6f%c%16.9f%16.9f%16.9f%9d\n", n, t,
               k > 1 ? '*' : ' ', t / pow(n, 0.8), t / n,
               t / (n * log(n)), k);
    }
}
 
void ej4_fib3() {
    int ns[] = {1000, 10000, 100000, 1000000, 10000000};
    int i, n, k;
    double t;
 
    printf("\nTabla 3: fib3 - cotas sqrt(log n) (sub), log n (aj), "
           "n^0.5 (sobre)\n");
    printf("%10s%15s%16s%16s%16s%9s\n",
           "n", "t(n)", "t/sqrt(log(n))", "t/log(n)", "t/n^0.5", "K");
    for (i = 0; i < 5; i++) {
        n = ns[i];
        t = medir_tiempo(fib3, n, &k);
        printf("%10d%15.6f%c%16.9f%16.9f%16.9f%9d\n", n, t,
               k > 1 ? '*' : ' ', t / sqrt(log(n)), t / log(n),
               t / pow(n, 0.5), k);
    }
}
 
/* Ej. 4: comprobacion empirica de la complejidad (una tabla por algoritmo) */
void ej4() {
    printf("\nEj4 - tiempos en microsegundos (* = promedio de K ejec.)\n");
    ej4_fib1();
    ej4_fib2();
    ej4_fib3();
}
 
int main () {
    test_ej2();
    ej3();
    ej4();
    return 0;
}
 