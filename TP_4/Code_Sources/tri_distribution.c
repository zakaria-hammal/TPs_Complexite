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

// retourne le i-eme chiffre de x (i = 0 pour unites, 1 pour dizaines, ...)
static int cle(int x, int i)
{
    int p = 1;
    for (int j = 0; j < i; j++)
        p *= 10;
    return (x / p) % 10;
}

// tri par comptage stable en temps lineaire O(n) selon le chiffre i
static void TriAux(int T[], int n, int i)
{
    int C[10] = {0};
    int *B = malloc((size_t)n * sizeof(int));
    if (!B) return;

    for (int j = 0; j < n; j++)
        C[cle(T[j], i)]++;

    for (int d = 1; d < 10; d++)
        C[d] += C[d - 1];

    // parcours inverse pour conserver la stabilite du tri
    for (int j = n - 1; j >= 0; j--) {
        int d = cle(T[j], i);
        B[--C[d]] = T[j];
    }

    memcpy(T, B, (size_t)n * sizeof(int));
    free(B);
}

// tri par base sur k chiffres
static void TriBase(int T[], int n, int k)
{
    for (int i = 0; i < k; i++)
        TriAux(T, n, i);
}

// determine le nombre de chiffres k a partir du nom de fichier ou du max
static int determiner_k(const char *path, const int T[], int n)
{
    const char *p = strstr(path, "_k");
    if (p) return atoi(p + 2);

    int mx = 0;
    for (int i = 0; i < n; i++)
        if (T[i] > mx) mx = T[i];
    int k = 1;
    while (mx >= 10) { mx /= 10; k++; }
    return k;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage : %s fichier1 [fichier2 ...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("algo,n,k,temps_s\n");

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

        int k = determiner_k(argv[a], orig, n);
        double total = 0.0;
        for (int r = 0; r < REPS; r++) {
            memcpy(buf, orig, (size_t)n * sizeof(int));
            clock_t t0 = clock();
            TriBase(buf, n, k);
            total += (double)(clock() - t0) / CLOCKS_PER_SEC;
        }

        printf("TriBase,%d,%d,%.6f\n", n, k, total / REPS);
        fflush(stdout);

        free(orig);
        free(buf);
    }

    return EXIT_SUCCESS;
}

