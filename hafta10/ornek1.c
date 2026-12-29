#include <stdio.h>

#define N 5

const char *sehir[N] = {"Istanbul", "Ankara", "Izmir", "Bursa", "Antalya"};
int graf[N][N];   /* komsuluk matrisi */

void kenarEkle(int u, int v) {
    graf[u][v] = 1;
    graf[v][u] = 1;   /* yonsuz graf */
}

void BFS(int baslangic) {
    int ziyaret[N] = {0};
    int kuyruk[N];
    int on = 0, arka = 0;

    ziyaret[baslangic] = 1;
    kuyruk[arka++] = baslangic;

    while (on < arka) {
        int u = kuyruk[on++];
        printf("%s  ", sehir[u]);

        for (int v = 0; v < N; v++) {
            if (graf[u][v] && !ziyaret[v]) {
                ziyaret[v] = 1;
                kuyruk[arka++] = v;
            }
        }
    }
}

void DFS(int u, int ziyaret[]) {
    ziyaret[u] = 1;
    printf("%s  ", sehir[u]);

    for (int v = 0; v < N; v++) {
        if (graf[u][v] && !ziyaret[v])
            DFS(v, ziyaret);
    }
}

int main(void) {
    /* 0:A  1:B  2:C  3:D  4:E */
    kenarEkle(0, 1);  /* Istanbul - Ankara */
    kenarEkle(0, 3);  /* Istanbul - Bursa  */
    kenarEkle(1, 2);  /* Ankara - Izmir    */
    kenarEkle(1, 4);  /* Ankara - Antalya  */
    kenarEkle(3, 4);  /* Bursa - Antalya   */

    printf("BFS: ");
    BFS(0);

    int ziyaret[N] = {0};
    printf("\nDFS: ");
    DFS(0, ziyaret);
    printf("\n");

    return 0;
}