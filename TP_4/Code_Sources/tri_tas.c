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

// insere une valeur dans le tas min (indices 1..taille)
static void inserer(int tas[], int *taille, int val)
{
    int i = ++(*taille);
    while (i > 1 && tas[i / 2] > val) {
        tas[i] = tas[i / 2];
        i /= 2;
    }
    tas[i] = val;
}

// supprime et retourne le minimum a la racine du tas
static int supprimer_min(int tas[], int *taille)
{
    int min = tas[1];
    int dernier = tas[(*taille)--];
    int i = 1;

    while (2 * i <= *taille) {
        int fils = 2 * i;
        if (fils + 1 <= *taille && tas[fils + 1] < tas[fils])
            fils++;
        if (dernier <= tas[fils])
            break;
        tas[i] = tas[fils];
        i = fils;
    }
    if (*taille > 0)
        tas[i] = dernier;

    return min;
}

// tri par tas min : construction par insertions puis extractions successives
static void triParTas(int T[], int n)
{
    int *tas = malloc((size_t)(n + 1) * sizeof(int));
    if (!tas) return;

    int taille = 0;
    for (int i = 0; i < n; i++)
        inserer(tas, &taille, T[i]);

    for (int i = 0; i < n; i++)
        T[i] = supprimer_min(tas, &taille);

    free(tas);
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
            triParTas(buf, n);
            total += (double)(clock() - t0) / CLOCKS_PER_SEC;
        }

        printf("TriParTas,%d,%.6f\n", n, total / REPS);
        fflush(stdout);

        free(orig);
        free(buf);
    }

    return EXIT_SUCCESS;
}

