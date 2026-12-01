#include <stdio.h>
#include <stdlib.h>

#define VMAX 1000000000ULL     
#define N_RADIX 1000000        


static const int TAILLES_ALEA[] = {1000, 2000, 5000, 10000, 20000, 50000,
                                   100000, 200000, 500000, 1000000, 2000000};
static const int TAILLES_TRIEES[] = {1000, 2000, 5000, 10000, 20000, 50000};

static unsigned long long etat = 88172645463325252ULL;
static unsigned long long alea(void)
{
    etat ^= etat << 13;
    etat ^= etat >> 7;
    etat ^= etat << 17;
    return etat;
}

static FILE *ouvrir(const char *nom, int n)
{
    FILE *f = fopen(nom, "w");
    if (!f) { fprintf(stderr, "Impossible de creer %s\n", nom); exit(EXIT_FAILURE); }
    fprintf(f, "%d\n", n);
    printf("%s\n", nom);
    return f;
}

static void ecrire_alea(const char *nom, int n, unsigned long long borne)
{
    FILE *f = ouvrir(nom, n);
    for (int i = 0; i < n; i++)
        fprintf(f, "%llu\n", alea() % borne);
    fclose(f);
}

// tableau strictement croissant (meilleur cas) ou strictement decroissant
static void ecrire_trie(const char *nom, int n, int croissant)
{
    FILE *f = ouvrir(nom, n);
    unsigned long long pas = (VMAX - 1) / n;
    for (int i = 0; i < n; i++)
        fprintf(f, "%llu\n", (croissant ? i : n - 1 - i) * pas);
    fclose(f);
}

int main(void)
{
    char nom[100];

    // tableaux aleatoires, taille n croissante (cas moyen)
    for (size_t t = 0; t < sizeof TAILLES_ALEA / sizeof *TAILLES_ALEA; t++) {
        sprintf(nom, "rand_%d.txt", TAILLES_ALEA[t]);
        ecrire_alea(nom, TAILLES_ALEA[t], VMAX);
    }

    // tableaux tries (meilleur cas) et inverses (pire cas)
    for (size_t t = 0; t < sizeof TAILLES_TRIEES / sizeof *TAILLES_TRIEES; t++) {
        sprintf(nom, "sorted_%d.txt", TAILLES_TRIEES[t]);
        ecrire_trie(nom, TAILLES_TRIEES[t], 1);
        sprintf(nom, "reverse_%d.txt", TAILLES_TRIEES[t]);
        ecrire_trie(nom, TAILLES_TRIEES[t], 0);
    }

    // tri par base : n fixe, valeurs dans [0, 10^k - 1], k = 1..9
    unsigned long long borne = 1;
    for (int k = 1; k <= 9; k++) {
        borne *= 10;
        sprintf(nom, "radix_k%d_n%d.txt", k, N_RADIX);
        ecrire_alea(nom, N_RADIX, borne);
    }

    return EXIT_SUCCESS;
}