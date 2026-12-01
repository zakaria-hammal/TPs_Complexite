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

static void permuter(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// version standard du tri a bulles
static void TriBulle(int T[], int n)
{
    int changement = 1;
    while (changement) {
        changement = 0;
        for (int i = 0; i < n - 1; i++) {
            if (T[i] > T[i + 1]) {
                permuter(&T[i], &T[i + 1]);
                changement = 1;
            }
        }
    }
}

// version optimisee : reduit la borne superieure m a chaque passage
static void TriBulleOpt(int T[], int n)
{
    int m = n - 1;
    int changement = 1;
    while (changement) {
        changement = 0;
        for (int i = 0; i < m; i++) {
            if (T[i] > T[i + 1]) {
                permuter(&T[i], &T[i + 1]);
                changement = 1;
            }
        }
        m--;
    }
}

static double mesurer(void (*tri)(int *, int), const int *orig, int *buf, int n)
{
    double total = 0.0;
    for (int r = 0; r < REPS; r++) {
        memcpy(buf, orig, (size_t)n * sizeof(int));
        clock_t t0 = clock();
        tri(buf, n);
        total += (double)(clock() - t0) / CLOCKS_PER_SEC;
    }
    return total / REPS;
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

        printf("TriBulle,%d,%.6f\n", n, mesurer(TriBulle, orig, buf, n));
        printf("TriBulleOpt,%d,%.6f\n", n, mesurer(TriBulleOpt, orig, buf, n));
        fflush(stdout);

        free(orig);
        free(buf);
    }

    return EXIT_SUCCESS;
}

