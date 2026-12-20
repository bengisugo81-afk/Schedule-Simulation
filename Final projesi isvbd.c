#include <stdio.h>

#define MAX 10
#define MAXB 1000
#define MAXQ 10000

typedef struct {
    int id, at, bt, kalan, bitis;
} Process;

typedef struct {
    int id, bas, bit;
} Blok;

Blok bloklar[MAXB];
int blokSayisi = 0;

void blokEkle(int id, int bas, int bit) {
    if (blokSayisi > 0 && bloklar[blokSayisi - 1].id == id && bloklar[blokSayisi - 1].bit == bas) {
        bloklar[blokSayisi - 1].bit = bit;
        return;
    }
    if (blokSayisi >= MAXB) return;
    bloklar[blokSayisi].id = id;
    bloklar[blokSayisi].bas = bas;
    bloklar[blokSayisi].bit = bit;
    blokSayisi++;
}

void fcfs(Process p[], int n) {
    int zaman = 0;
    for (int i = 0; i < n; i++) {
        if (zaman < p[i].at) {
            blokEkle(0, zaman, p[i].at);
            zaman = p[i].at;
        }
        blokEkle(p[i].id, zaman, zaman + p[i].bt);
        zaman += p[i].bt;
        p[i].bitis = zaman;
    }
}

void sjf(Process p[], int n) {
    int zaman = 0, biten = 0;
    while (biten < n) {
        int sec = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].bitis == 0 && p[i].at <= zaman && (sec == -1 || p[i].bt < p[sec].bt))
                sec = i;
        }
        if (sec == -1) {
            int enKucuk = -1;
            for (int i = 0; i < n; i++)
                if (p[i].bitis == 0 && (enKucuk == -1 || p[i].at < enKucuk))
                    enKucuk = p[i].at;
            blokEkle(0, zaman, enKucuk);
            zaman = enKucuk;
            continue;
        }
        blokEkle(p[sec].id, zaman, zaman + p[sec].bt);
        zaman += p[sec].bt;
        p[sec].bitis = zaman;
        biten++;
    }
}

void roundRobin(Process p[], int n, int quantum) {
    int kuyruk[MAXQ];
    int bas = 0, son = 0;
    int eklendi[MAX] = {0};
    int zaman = 0, biten = 0;

    for (int i = 0; i < n; i++)
        p[i].kalan = p[i].bt;

    for (int i = 0; i < n; i++)
        if (p[i].at <= zaman) { eklendi[i] = 1; kuyruk[son++] = i; }

    while (biten < n) {
        if (bas == son) {
            int enKucuk = -1;
            for (int i = 0; i < n; i++)
                if (!eklendi[i] && (enKucuk == -1 || p[i].at < enKucuk))
                    enKucuk = p[i].at;
            blokEkle(0, zaman, enKucuk);
            zaman = enKucuk;
            for (int i = 0; i < n; i++)
                if (!eklendi[i] && p[i].at <= zaman) { eklendi[i] = 1; kuyruk[son++] = i; }
            continue;
        }
        int i = kuyruk[bas++];
        int sure = p[i].kalan < quantum ? p[i].kalan : quantum;
        blokEkle(p[i].id, zaman, zaman + sure);
        zaman += sure;
        p[i].kalan -= sure;
        for (int j = 0; j < n; j++)
            if (!eklendi[j] && p[j].at <= zaman) { eklendi[j] = 1; kuyruk[son++] = j; }
        if (p[i].kalan > 0) {
            kuyruk[son++] = i;
        } else {
            p[i].bitis = zaman;
            biten++;
        }
    }
}

void gantiYazdir() {
    printf("\nGantt Semasi:\n");
    for (int i = 0; i < blokSayisi; i++) {
        if (bloklar[i].id == 0) printf("| bos ");
        else printf("| P%d  ", bloklar[i].id);
    }
    printf("|\n");
    for (int i = 0; i < blokSayisi; i++)
        printf("%-6d", bloklar[i].bas);
    printf("%d\n", bloklar[blokSayisi - 1].bit);
}

void sonucYazdir(Process p[], int n) {
    double toplamTat = 0, toplamWt = 0;
    printf("\nProcess  Varis  Calisma  Bitis  Turnaround  Bekleme\n");
    for (int i = 0; i < n; i++) {
        int tat = p[i].bitis - p[i].at;
        int wt = tat - p[i].bt;
        toplamTat += tat;
        toplamWt += wt;
        printf("P%-7d %-6d %-8d %-6d %-11d %d\n", p[i].id, p[i].at, p[i].bt, p[i].bitis, tat, wt);
    }
    printf("\nOrtalama Turnaround: %.2f\n", toplamTat / n);
    printf("Ortalama Bekleme   : %.2f\n", toplamWt / n);
}

int main() {
    Process p[MAX];
    int n;

    printf("=== CPU Zamanlama Simulatoru ===\n");
    printf("Process sayisi (1-%d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Gecersiz sayi.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("P%d varis zamani ve calisma suresi: ", p[i].id);
        scanf("%d %d", &p[i].at, &p[i].bt);
        if (p[i].at < 0) p[i].at = 0;
        if (p[i].bt < 1) p[i].bt = 1;
    }

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].at > p[j + 1].at) {
                Process gecici = p[j];
                p[j] = p[j + 1];
                p[j + 1] = gecici;
            }

    int secim = -1;
    while (secim != 0) {
        printf("\n1) FCFS\n2) SJF\n3) Round Robin\n0) Cikis\nSecim: ");
        scanf("%d", &secim);
        if (secim < 1 || secim > 3) continue;

        for (int i = 0; i < n; i++) p[i].bitis = 0;
        blokSayisi = 0;

        if (secim == 1) {
            fcfs(p, n);
        } else if (secim == 2) {
            sjf(p, n);
        } else {
            int q;
            printf("Quantum: ");
            scanf("%d", &q);
            if (q < 1) q = 1;
            roundRobin(p, n, q);
        }

        gantiYazdir();
        sonucYazdir(p, n);
    }
    return 0;
}
