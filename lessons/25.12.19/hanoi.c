#include <stdio.h>

void m(char a, char b) {
    printf("m %c -> %c\n", a, b);
}

void h(int n, char o, char t, char e) {
    int total = (1 << n) - 1;
    char box[100];
    int i;
    for ( i = 1; i <= n; i++) {
        box[i] = o;
    }
    for ( i = 1; i <= total; i++) {
        int k = 1;
        int p = i;
        while ((p & 1) == 0) {
            k++;
            p >>= 1;
        }
        char f = box[k];
        char d;
        if (k == 1) {
            d = (f == o) ? e : (f == e ? o : t);
        } else {
            if (box[1] != o && box[1] != e) {
                d = (f == o) ? e : o;
            } else {
                d = (f == o) ? t : (f == t ? e : o);
            }
        }
        m(f, d);
        box[k] = d;
    }
}

int main() {
    h(3, 'A', 'B', 'C');
    return 0;
}