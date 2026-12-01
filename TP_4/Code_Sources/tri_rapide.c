#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define REPS 10

// lit un tableau de taille n depuis un fichier genere par gen_data
static int *lire_tableau(const char *path, int *n)
{
    FILE *f = fopen(path, "r");
    if (!f) return NULL;
    if (fscanf(f, "%d", n) != 1 || *n <= 0) { fclose(f); return NULL; }
    int *T = malloc((size_t)(*n) * sizeof(int));
    if (T) {
        for (int i = 0; i < *n; i++) {
            if (fscanf(f, "%d", &T[i]) != 1) { free(T); T = NULL; break; }
        }
    }
    fclose(f);
    return T;
}

// partitionnement de Hoare autour du premier element tab[d]
static int partitionner(int tab[], int d, int f)
{
    int eltPivot = tab[d];
    int i = d - 1;
    int j = f + 1;

    while (1) {
        do { i++; } while (tab[i] < eltPivot);
        do { j--; } while (tab[j] > eltPivot);
        if (i >= j) return j;
        int x = tab[i];
        tab[i] = tab[j];
        tab[j] = x;
    }
}

// tri rapide recursif sur le sous-tableau tab[p..r]
static void triRapide(int tab[], int p, int r)
{
    if (p < r) {
        int q = partitionner(tab, p, r);
        triRapide(tab, p, q);
        triRapide(tab, q + 1, r);
    }
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage : %s fichier1 [fichier2 ...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("algo,n,temps_s\n");

    for (int a = 1; a < argc; a++) {
        int n = 0;
        int *orig = lire_tableau(argv[a], &n);
        int *buf = orig ? malloc((size_t)n * sizeof(int)) : NULL;
        if (!orig || !buf) {
            fprintf(stderr, "Erreur avec %s\n", argv[a]);
            free(orig);
            free(buf);
            continue;
        }

        double total = 0.0;
        for (int r = 0; r < REPS; r++) {
            memcpy(buf, orig, (size_t)n * sizeof(int));
            clock_t t0 = clock();
            triRapide(buf, 0, n - 1);
            total += (double)(clock() - t0) / CLOCKS_PER_SEC;
        }

        printf("TriRapide,%d,%.6f\n", n, total / REPS);
        fflush(stdout);

        free(orig);
        free(buf);
    }

    return EXIT_SUCCESS;
}

