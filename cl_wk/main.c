#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>

// Din carte la pc
// Pag.22-ex.11,12
// Pag.23-ex.10
// Pag.24-ex.20,21,26,27
// Pag.25-ex.29
// Pag.26-ex.30,33,41
// Pag.27-ex.42,48
// Pag.28-ex.54,56

int minNum(int n, int min, int *min_ptr){
    if (n == 0) return min;  

    if (min > *min_ptr){
        min = *min_ptr;
    }

    return minNum(--n, min, ++min_ptr);
}

int ccmdc(int a,int b){
    if (b == 0) return a;
    else return ccmdc(b,a%b);
}

int ccmdcV2(int a,int b){
    if (a == b) return a;
    if (a > b) return ccmdcV2(a-b, b);
    else return ccmdc(a,b-a);
}

void hanoi(int n, char a, char b, char c) {
    if (n == 0) return;

    hanoi(n - 1, a, c, b);
    printf("%c -> %c\n", a, c);
    hanoi(n - 1, b, a, c);
}

void genereaza(int a[], int n, int k, int t) {
    if (t == n) {
        for (int i = 0; i < n; i++)
            printf("%d ", a[i]);
        printf("\n");
    } else {
        for (int j = 1; j <= k; j++) {
            a[t] = j;
            genereaza(a, n, k, t + 1);
        }
    }
}

int determinant(int n, int a[n][n]) {
    if (n == 1)
        return a[0][0];

    int det = 0;

    for (int j = 0; j < n; j++) {
        int b[n-1][n-1];

        for (int i = 1; i < n; i++) {
            int col = 0;
            for (int k = 0; k < n; k++) {
                if (k != j)
                    b[i-1][col++] = a[i][k];
            }
        }

        int semn = (j % 2 == 0) ? 1 : -1;
        det += semn * a[0][j] * determinant(n-1, b);
    }

    return det;
}

int reverseHelper(int n, int rev) {
    if (n == 0)
        return rev;

    return reverseHelper(n / 10, rev * 10 + n % 10);
}

int reverse(int n) {
    return reverseHelper(n, 0);
}

int main(){
    //Pr 1,2,3 pag 131, 137 pr 1 140 pr 14 , pr 6 pag 134, pr 10 pag 139
    int n = 3492;

    printf("n: %d", reverse(n));

    /////////////////////////////////////////////
    // int n;

    // printf("n = ");
    // scanf("%d", &n);

    // if (n < 1 || n > 10)
    //     return 1;

    // int a[n][n];

    // for (int i = 0; i < n; i++)
    //     for (int j = 0; j < n; j++)
    //         scanf("%d", &a[i][j]);

    // printf("Determinantul = %d\n", determinant(n, a));

    /////////////////////////////////////////////

    // int a[30], n, k, t = 0;

    // printf("Introdu n, k: ");
    // scanf("%d %d", &n, &k);

    // if (n < 1 || n > 30 || k < 1)
    //     return 1;

    // genereaza(a, n, k, t);

    /////////////////////////////////////////////
    // int a = 987654321, b = 123456789;

    // printf("Euclid: %d", ccmdcV2(a,b));   

    /////////////////////////////////////////////
    // int n;
    // printf("Numarul de discuri: ");
    // scanf("%d", &n);

    // if (n < 1) return 1;

    // hanoi(n, 'A', 'B', 'C');
    // return 0;
    /////////////////////////////////////////////
    // const int n = 100;

    // int v[n];

    // for(int i = 0; i  < n ; i++) v[i] = rand() % 50 + 3;

    // printf("Vector: ");

    // for(int i = 0; i < n; i++) printf("%d ", v[i]);

    // printf("\n\n");

    // int *temp = v;

    // printf("Min = %d", minNum(n,v[0], temp++));

    /////////////////////////////////////////////
    // int a = 987654321, b = 123456789;

    // printf("Euclid: %d", ccmdc(a,b));
    ////////////////////////////////////////////

    //P-22 Ex11 a
    //int n;

    // do {
    //     printf("introdu n(2 cifre): ");
    // }while(n < 10 || n >100);

    // printf("%d", n % 10 == n / 10 );

    //P-22 Ex11b 
    // int a,b,c,d,e,s;

    // printf("Intrdoucin ordine a,b,c,d,e,x,s");

    // scanf("%d%d%d%d%d%d%d",a,b,c,d,e,s);

    // if (s == -b/a)printf("S este solutie a ecuatiei: %dx + %d = 0",a,b);
    // else if (s == (-d + sqrt(d*d+(-4)*e*c))/(2*c) || s == (-d - sqrt(d*d+(-4)*e*c))/(2*c)) printf("S solutie a ecuatiei: %dx^2 + %dx + %d",c,d,e);
    // printf("Solutia nu se potriveste");

    //P-22 Ex11c
    // int n,m,k;
    // printf(n % m == 0 && n % k != 0 ? "n indeplineste conditia" : "n nu indeplineste conditia");


    //P-22 Ex11/12d
    // int a,b,c;
    // printf(a*a + b*b == c*c || b*b + c*c == a*a || a*a + c*c == b*b ? "laturile sunt pitagoriene" : "laturile nu sunt pitagoriene");

    //P-22 Ex11e
    // int a,b,c;
    // printf( a + b < c || a + c < b || b + c < a ? "nu exista triunghi" : "Exista triunghi" )

    //P-22 Ex11f
    // int a,b,c;
    // printf((-b + sqrt(b*b+(-4)*a*c))/(2*a) >= 0 && (-b - sqrt(b*b+(-4)*a*c))/(2*a) < 0 || (-b + sqrt(b*b+(-4)*a*c))/(2*a) <= 0 && (-b - sqrt(b*b+(-4)*a*c))/(2*a) > 0 ? "ecuatia are exact o radacina pozitiva" : "ecuatia nu are exact o radacina pozitiva");  

    //P-22 Ex11h
    // int n;
    // printf(n / 100 >= 1 && n / 100 < 10 ? "nr este de 3 cifre" : "nr nu este de 3 cifre");

    //P-24 Ex20
    // int a,b,c;

    // if(a < b && c > b) printf("Crescator:%d,%d,%d\nDescrescator:%d,%d,%d\n", a,b,c,c,b,a);
    // else if(a > b && a < c)printf("Crescator:%d,%d,%d\nDescrescator:%d,%d,%d\n", b,a,c,c,a,b);
    // else printf("Crescator:%d,%d,%d\nDescrescator:%d,%d,%d\n", c,b,a,a,b,c);

    //P-24 Ex21
    // int a,b,c

    // if (a <= 0 || b <= 0 || c <= 0 || a + b + c != 180)printf("Nu este triunghi");
    // else {
    //     if (a != b != c)printf("Triunghi scalen");
    //     else if ( a == b == c) printf("Triunghi echilateral");
    //     else printf("Triunghi isoscel");
    // }

    //P-24 Ex24
    // int n, prod = 1;

    // for(int i = 1; i <= n; i++)prod *= i;

    // printf("Ultima cifra a produsului %d", prod % 10);

    //P-25 Ex29
    // const int n = rand()%100 + 1;

    // int v[n];  
    // int max = 0;
    // uint flag = 0;

    // int prag;

    // printf("Intrdou valoarea maxima limita : ");
    // scanf("%d", &prag);

    //A)
    // for(int i = 0; i < n; i++)
    // {
    //     v[i] = rand()%100 - 50;
    //     if (i == 0) max = v[i];
    //     else if (max < v[i]) max = v[i];
    //     printf("%4d", v[i]);
    // }

    //B)
    // for(int i = 0; i < n; i++)
    // {
    //     v[i] = rand()%100 - 50;
    //     if ((i == 0 || max < v[i]) && v[i] <= prag){
    //         max = v[i]; 
    //         flag = 1;
    //     }
    //     printf("%4d", v[i]);
    // }

    // printf("\n\n");

    // if (flag == 0 ) printf("Nu exista numere mai mici de %d", prag); 
    // else printf("Maximu in %d este %d", prag, max);

    // printf("\n");

    // printf("\n");
    
    // int max = v[0];

    // int pos[n];
    // int j = 0;

    // //A)
    // for(int i = 0; i< n; i++){
    //     if (max > v[i])continue;
    //     max = v[i];
    // }

    // for(int i = 0; i< n; i++){
    //     if (max != v[i])continue;
    //     pos[j] = i;
    //     j++;
    // }

    // printf("Nr maximal e %d\n", max);
    
    // printf("Pos: ");
    // for(int i = 0; i < j; i++)printf("%d ", pos[i]);
    // printf("\n");

    //Ex13 p53

    // int n;

    // printf("Intrdou n de la tastiera: ");

    // scanf("%d", &n);

    // int v[n];

    // for(int i = 0; i < n; i++){
    //    printf("Introdu v[%d]: ", i) ;
    //    scanf("%d", &v[i]);
    // }

    // printf("\nVectorul: ");

    // for(int i = 0; i < n; i++) printf("%d ", v[i]);

    // bool f = true;

    // for(int i = 0; i < n/2; i++)
    //     if(v[i] != v[n-i-1]){
    //         f = false;
    //         break;
    //     }

    // printf("\n");

    // if(f)printf("Vectorul este simetric");
    // else printf("Vectorul nu este simetric");

    // printf("\n");

    //Ex23 p56
    // int n;

    // printf("Intrdou n de la tastiera: ");

    // scanf("%d", &n);

    // int v[n];

    // for(int i = 0; i < n; i++){
    //    printf("Introdu v[%d]: ", i) ;
    //    scanf("%d", &v[i]);
    // }

    // printf("\nVectorul: ");

    // for(int i = 0; i < n; i++) printf("%d ", v[i]);

    // int ctr = 0;
    // int ctr_f = 0;

    // for(int i = 0; i < n; i++){
    //     if(v[i] != 0 )ctr = 0;
    //     if(ctr_f < ctr) ctr_f = ctr;
    //     ctr++;
    // }

    // printf("Cea mai lunga secventa de zeroruri e %d", ctr_f);

    //Ex7 p/65

    // int x, y;

    // printf("Intrdou nr de randuri: ");
    // scanf("%d", &x);

    // printf("Intrdou nr de coloane: ");
    // scanf("%d", &y);

    // int m[x][y];

    // for(int i = 0; i < x; i++)
    //     for(int j = 0; j < y; j++)
    //         m[i][j] = rand()%19 - 9;

    // printf("\n"); 

    // for(int i = 0; i < x; i++){
    //     for(int j = 0; j < y; j++)printf("%3d ", m[i][j]);
    //     printf("\n");
    // }

    // printf("\n");

    // int s = 0;
    // int ctr = 0;

    // for(int i = 0; i < x; i++)
    //     for(int j = 0; j < y; j++)
    //         if(m[i][j] > 0){
    //             s += m[i][j]; 
    //             ctr++;
    //         }

    // printf("Medica aritmetica a elemntelor pozitive este %.2f \n", (float)s/ctr);

    //Pr11 p65

    // int x, y;

    // printf("Intrdou nr de randuri: ");
    // scanf("%d", &x);

    // printf("Intrdou nr de coloane: ");
    // scanf("%d", &y);

    // int m[x][y];

    // for(int i = 0; i < x; i++)
    //     for(int j = 0; j < y; j++)
    //         m[i][j] = rand()%19 - 9;

    // printf("\n"); 

    // for(int i = 0; i < x; i++){
    //     for(int j = 0; j < y; j++)printf("%3d ", m[i][j]);
    //     printf("\n");
    // }

    // printf("\n");

    // int s = 0;
    // int p = 1;
    // bool f = true;

    // //c)
    // for(int i = 0; i < x; i++)
    //     for(int j = 0; j < y; j++)
    //         if((m[i][j]%3 == 0 || m[i][j]%2 == 0) && m[i][j] != 0){
    //             s += m[i][j];
    //             p *= m[i][j];
    //             f = false;
    //         }

    // if(f)printf("Nu exista elemente divizibile cu 3");
    // else {
    //     printf("Suma este %d\n", s);
    //     printf("Produsul este %d", p);
    // }

    // printf("\n");

    // return 0;
    // //p66 ex 26
    // const int x = 4;
    // const int y = 2;
    // const int p = 6;

    // int m1[x][y], m2[y][p], m3[x][p];

    // for(int i = 0; i < x; i++)
    //     for(int j = 0; j < y; j++ ){
    //         m1[i][j] = rand()%20 - 10;
    //     }

    // for(int i = 0; i < y; i++)
    //     for(int j = 0; j < p; j++ ){
    //         m2[i][j] = rand()%20 - 10;
    //     }

    // printf("M1 :\n");

    // for(int i = 0; i < x; i++){
    //     for(int j = 0; j < y; j++ )
    //         printf("%3d ",m1[i][j]) ;
    //    printf("\n"); 
    // }

    // printf("\nM2 :\n");

    // for(int i = 0; i < y; i++){
    //     for(int j = 0; j < p; j++ )
    //         printf("%3d ",m2[i][j]) ;
    //    printf("\n"); 
//  }

    // printf("\nSum M3 :\n");

    // for(int i = 0; i < n; i++){
    //     for(int j = 0; j < n; j++ ){
    //         m3[i][j] = m2[i][j] + m1[i][j];
    //         printf("%3d ",m3[i][j]) ;
    //     }
    //    printf("\n"); 
    // }

    // for(int i = 0; i < n; i++)
    //     for(int j = 0; j < n; j++ )
    //         m3[i][j] = 0;

    // printf("\nProdus M3 :\n");

    // for(int i = 0 ; i < x; i++)
    //     for(int j = 0; j < p; j++)
    //         m3[i][j] = 0;

    // for(int i = 0; i < x; i++){
    //     for(int j = 0; j < p; j++ ){
    //         for(int z = 0; z < y; z++){
    //             m3[i][j] += m1[i][z] * m2[z][j];
    //         }
    //         printf("%3d ",m3[i][j]) ;
    //     }
    //    printf("\n"); 
    // }

    // const int n = 10;

    // int m[n][n];

    // printf("M1 :\n");

    // for(int i = 0; i < n; i++)
    //     for(int j = 0; j < n; j++ )
    //         m[i][j] = rand()%10;



    // for(int i = 0; i < n; i++){
    //     for(int j = 0; j < n; j++ ){
    //         printf("%d ",m[i][j]) ;
    //     }
    //    printf("\n"); 
    // }

    // printf("\nAbove main d :\n");

    // for(int i = 0; i < n; i++){
    //     for(int j = i + 1 ; j < n; j++ ){
    //         printf("%d ",m[i][j]);
    //     }
    //    printf("\n"); 
    // }

    // printf("\nBelow main d :\n");

    // for(int i = 1; i < n; i++){
    //     for(int j = 0; j < i; j++ ){
    //         printf("%d ",m[i][j]);
    //     }
    //    printf("\n"); 
    // }

    // printf("\nAbove second d :\n");

    // for(int i = 0; i < n; i++){
    //     for(int j = 0; j < n - i - 1; j++ ){
    //         printf("%d ",m[i][j]);
    //     }
    //    printf("\n"); 
    // }

    // printf("\nBelow second d :\n");

    // for(int i = 1; i < n; i++){
    //     for(int j = n-i; j < n ; j++){
    //         printf("%d ",m[i][j]);
    //     }
    //    printf("\n"); 
    // }

    // printf("\nLinie :\n");

    // for(int i = 0; i < n; i++){
    //     for(int j = i + 1 ; j < n; j++ ){
    //         printf("%d ",m[i][j]);
    //     }
    //    printf("\n"); 
    // }

    // printf("\ncoloane:\n");

    // for(int i = 1; i < n; i++){
    //     for(int j = 0; j < i; j++ ){
    //         printf("%d ",m[j][i]);
    //     }
    //    printf("\n"); 
    // }

    // printf("\nserpuit:\n");

    // for(int i = 0; i < n; i++){
    //     for(int j = i % 2 == 0 ? i + 1 : n - 1 ; i % 2 == 0 ? j < n : j > i; i % 2 == 0 ? j++ : j--){
    //         printf("%d ",m[i][j]);
    //     }
    //    printf("\n"); 
    // }

    //De extras la ecran elementele ca sa verificam inegalitatile 
    //De antrenat 3 extrageri pentru fiecare domeniu sa fie realizat lini coloane serpuni (dreapta jos stanga etc.)
    //Inegalitatile pentru taote 4 domenii i < j < n-1

    // int *p;
    // int a = 9;

    // p = &a;
    // *p = 10;

    // printf("%p\n",p);

    // printf("%d\n",*p);

    // ++(*p);

    // printf("%p\n",p);

    // printf("%d",*p);

    // printf("\n"); 

    // const int n = 5;  

    // int m[n][n];

    // for(int i = 0; i < n; i++)
    //     for(int j = 0; j < n; j++)
    //         m[i][j] = rand() % 10;

    // printf("Matrix: \n");

    // for(int i = 0; i < n; i++){
    //     for(int j = 0; j < n; j++)
    //         printf("%d ",m[i][j]); 
    //     printf("\n");
    // }

    // printf("\nPrimul Rand : ");

    // for(int i = 0;  i < n; i++){
    //     printf("%d ", m[0][i]);
    // } 

    // printf("\n");

    // printf("Ultima coloana : ");

    // for(int i = 0;  i < n; i++){
    //     printf("%d ", m[i][n-1]);
    // } 

    // printf("\n");

    // printf("Ultimul rand : ");

    // for(int i = 0;  i < n; i++){
    //     printf("%d ", m[n-1][i]);
    // } 

    // printf("\n");

    // printf("Prima coloana : ");

    // for(int i = 0;  i < n; i++){
    //     printf("%d ", m[i][0]);
    // } 

    // printf("\n");

    // printf("\nUn for:\n");

    // for(int i = 0; i < n; i++){
    //     printf("%d  ", m[0][i]);
    //     printf("%d  ", m[i][n-1]);
    //     printf("%d  ", m[n-1][i]);
    //     printf("%d  ", m[i][0]);
    //     printf("\n");
    // }

    // printf("\n");

    //prima linie ultima coloana

    // for(int i = 0; i < n; i++){
    //        for(int j = 0; j < n; j++){
    //             if(i == 0 || j == n-1 || i == n-1 || j == 0){
    //                 printf("%d ", m[i][j]);
    //             } 
    //        } 
    // }

    // for(int k = 0; k < n*n; k++){
    //     int i = k / n; 
    //     int j = k % n;
        
    //     if(i == 0 || i == n - 1 || j == 0 || j == n-1){
    //         printf("%d ", m[i][j]);
    //     }
    // }

    // int i = 0, j = 0;

    // int di[] = {0, 1, 0, -1};
    // int dj[] = {1, 0, -1, 0};

    // int dir = 0;

    // for(int k = 0; k < 4*n-4; k++){
    //     printf("%d ", m[i][j]);

    //     if (dir == 0 && j == n - 1)dir = 1;
    //     else if (dir == 1 && i == n - 1) dir = 2;
    //     else if (dir == 2 && j == 0) dir = 3;

        
    //     i += di[dir];
    //     j += dj[dir];
    // }


    // for(int k = 0; k < 4 * n - 4; k++){
    //     printf("%d ", m[i][j]);

    //     if(i == 0 && j < n-1)
    //         j++;
    //     else if (j == n-1 && i < n-1)
    //         i++;
    //     else if (i == n-1 && j > 0)
    //         j--;
    //     else 
    //         i--;
    // }

    printf("\n");

    //puts()
    //gets()

    // char t[100];
    // char t2[100];

    // printf("Intrdou textul: ");

    // fgets(t, sizeof(t), stdin);

    // // int ctr;
    // int n = strlen(t);

    // for(int i = 0; t[i] != 0; i++)
    //     if(t[i] == 'a' || t[i] == 'e' || t[i] == 'i' || t[i] == 'o' || t[i] == 'u')
    //         ctr++;

    // printf("Nr vocalelor este %d", ctr);

    // printf("\n");

    // int i = 0;
    // ctr = 0; 

    // while(t[i] != 0){
    //     if(t[i] == 'a' || t[i] == 'e' || t[i] == 'i' || t[i] == 'o' || t[i] == 'u')
    //         ctr++;
    //     i++;
    // }

    // printf("Nr vocalelor 2 este %d", ctr);

    // printf("\n");

    // while(t[i] != 0){
    //     if(t[i] == 'a' || t[i] == 'e' || t[i] == 'i' || t[i] == 'o' || t[i] == 'u')
    //         ctr++;
    //     i++;
    // }

    // char t[100];
    // char t2[100];

    // printf("Intrdou textul: ");

    // fgets(t, sizeof(t), stdin);

    // int n = strlen(t);

    // int i = 0;

    // while(t[i] != 0){
    //     t2[n-i-2] = t[i];
    //     i++;
    // }

    // t2[n-1] = 0;
    // t[n-1] = 0;

    // // printf("%s", t2);

    // printf("\n");

    // bool f = true;

    // i = 0;

    // while(t[i] != '\0'){
    //     if(t[i] != t2[i]){
    //         printf("t nui palindrom");
    //         f = false;
    //         break;
    //     }
    //     i++;
    // }

    // if(f)printf("t este palindrom");

    // printf("\n");

    // char t[100];
    // char t1[100];

    // fgets(t,sizeof(t),stdin);

    // int n = strlen(t);

    // t[n-1] = 0;

    // int i = 0;
    // int j = 0;

    // //V1

    // while(t[i] != 0) {
    //     if(t[i] == 'c' && t[i+1] == 's'){
    //         t1[j] = 'x';
    //         i++;
    //     }else {
    //         t1[j] = t[i];
    //     }
    //     j++;
    //     i++;
    // }

    // t1[j] = 0;

    // printf("%s", t1);
    // printf("\nV2\n");
    
    // i = 0;
    // j = 0; 

    // while(t[i] != 0) {
    //    if(t[i] == 'c' && t[i+1] == 's'){
    //         printf("\n%d\n", i);
    //         t[i] = 'x';
    //         i++;
    //         while(t[i+1] != 0 ){
    //             if(t[i+1] == 'c' && t[i+2] == 's'){
    //                 printf("\nnigga %c %c %d\n", t[i], t[i+1], i);
    //                 break;
    //             }
    //             t[i] = t[i+1];
    //             i++;
    //         }
    //    }else i++;
    // }

    // printf("%s\n", t);

 //ex34
    // char t1[100], t2[100];

    // printf("Entere t1: ");
    // fgets(t1,100,stdin); 

    // printf("Entere t2: ");
    // fgets(t2,100,stdin); 

    // t1[strcspn(t1,"\n")] = '\0';
    // t2[strcspn(t2,"\n")] = '\0';

    // int n1 = strlen(t1);
    // int n2 = strlen(t2);

    // if(n1 != n2){
    //     printf("no");
    //     return 1;
    // }

    // char *p1 = t1, *p2 = t2 ;

    // int freq[256] = {0};

    // for(int i  = 0 ; i < n1; i++){
    //     freq[*p1++]++;
    //     freq[*p2++]--;
    // }

    // for(int i = 0; i < 256; i++){
    //     if(freq[i] != 0){
    //         printf("no");
    //         return 1;
    //     }
    // }

    // printf("da");

    //ex 35

    // char t[100];

    // printf("Entere t: ");
    // fgets(t,100,stdin); 

    // t[strcspn(t,"\n")] = '\0';

    // int n = strlen(t);

    // char *p = t;

    // int freq[256] = {0};

    // for(int i = 0; i < n; i++){
    //     freq[*p++]++;
    // }

    // int ctr = 0;

    // for(int i = 0; i < 256; i++)if(freq[i] != 0) ctr++;
  
    // printf("Sunt %d in cuvant", ctr);

    //36
    // char t[100];

    // printf("Entere t: ");
    // fgets(t,100,stdin); 

    // t[strcspn(t,"\n")] = '\0';

    // int n = strlen(t);

    // for(int i = 0; i < n; i++){
    //     if(t[i] == ' '){
    //         printf("\n");
    //         continue;
    //     }
    //     printf("%c", t[i]);
    // }

    // printf("\n");


    return 0;
}

//pr 20,21,22,24 p56 p53 pr 12;
//82 34 35 36