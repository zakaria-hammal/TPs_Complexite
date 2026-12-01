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

// tri gnome : avance si ordonne, permute et recule sinon
static void triGnome(int T[], int n)
{
    int i = 0;
    while (i < n - 1) {
        if (T[i] <= T[i + 1]) {
            i++;
        } else {
            int tmp = T[i];
            T[i] = T[i + 1];
            T[i + 1] = tmp;
            if (i > 0)
                i--;
            else
                i++;
        }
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
            triGnome(buf, n);
            total += (double)(clock() - t0) / CLOCKS_PER_SEC;
        }

        printf("TriGnome,%d,%.6f\n", n, total / REPS);
        fflush(stdout);

        free(orig);
        free(buf);
    }

    return EXIT_SUCCESS;
}

