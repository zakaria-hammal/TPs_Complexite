import os
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

BASE_DIR = os.path.dirname(os.path.abspath(__file__))


def lire_csv(chemin):
    """Lit un CSV en gerant automatiquement UTF-16 (redirection PowerShell '>') ou UTF-8."""
    with open(chemin, "rb") as f:
        debut = f.read(2)
    encodage = "utf-16" if debut in (b"\xff\xfe", b"\xfe\xff") else "utf-8"
    return pd.read_csv(chemin, encoding=encodage)


def charger_csv(nom_fichier, algo=None):
    """Charge un fichier CSV depuis le dossier graphes/ et le trie par n."""
    chemin = os.path.join(BASE_DIR, nom_fichier)
    if not os.path.exists(chemin):
        print(f"[INFO] Fichier manquant (ignore) : {nom_fichier}")
        return None
    df = lire_csv(chemin)
    if algo is not None:
        df = df[df["algo"] == algo]
    if df.empty:
        return None
    return df.sort_values(by="n")


def courbe_theorique(n, temps, mode):
    """Calcule une courbe theorique ajustee sur le dernier point experimental."""
    n = np.asarray(n, dtype=float)
    temps = np.asarray(temps, dtype=float)
    if len(n) == 0 or temps[-1] <= 0:
        return None
    if mode == "n":
        return (temps[-1] / n[-1]) * n
    if mode == "nlogn":
        return (temps[-1] / (n[-1] * np.log2(n[-1]))) * (n * np.log2(n))
    if mode == "n2":
        return (temps[-1] / (n[-1] ** 2)) * (n ** 2)
    return None


def sauvegarder(nom_png):
    chemin = os.path.join(BASE_DIR, nom_png)
    plt.tight_layout()
    plt.savefig(chemin, dpi=300)
    plt.close()
    print(f"[OK] Genere : {nom_png}")


def graphe_tri_bulles():
    """Compare TriBulle et TriBulleOpt (cas moyen, pire cas et meilleur cas)."""
    b_rand = charger_csv("bulles_rand.csv", "TriBulle")
    bo_rand = charger_csv("bulles_rand.csv", "TriBulleOpt")
    b_rev = charger_csv("bulles_reverse.csv", "TriBulle")
    bo_rev = charger_csv("bulles_reverse.csv", "TriBulleOpt")

    if any(df is not None for df in (b_rand, bo_rand, b_rev, bo_rev)):
        plt.figure(figsize=(10, 6))
        if b_rand is not None:
            plt.plot(b_rand["n"], b_rand["temps_s"], marker="o", label="TriBulle (aleatoire)")
        if bo_rand is not None:
            plt.plot(bo_rand["n"], bo_rand["temps_s"], marker="s", label="TriBulleOpt (aleatoire)")
        if b_rev is not None:
            plt.plot(b_rev["n"], b_rev["temps_s"], marker="^", linestyle="-.", label="TriBulle (pire cas / inverse)")
            theo = courbe_theorique(b_rev["n"], b_rev["temps_s"], "n2")
            if theo is not None:
                plt.plot(b_rev["n"], theo, linestyle="--", color="gray", label="Theorique O(n^2)")
        if bo_rev is not None:
            plt.plot(bo_rev["n"], bo_rev["temps_s"], marker="v", linestyle="-.", label="TriBulleOpt (pire cas / inverse)")

        plt.title("Tri a bulles vs Tri a bulles optimise (cas moyen et pire cas)")
        plt.xlabel("Taille du tableau (n)")
        plt.ylabel("Temps d'execution (secondes)")
        plt.grid(True)
        plt.legend()
        sauvegarder("tri_bulles_cas_moyen_pire.png")

    b_sort = charger_csv("bulles_sorted.csv", "TriBulle")
    bo_sort = charger_csv("bulles_sorted.csv", "TriBulleOpt")
    if b_sort is not None or bo_sort is not None:
        plt.figure(figsize=(10, 6))
        if b_sort is not None:
            plt.plot(b_sort["n"], b_sort["temps_s"], marker="o", label="TriBulle (meilleur cas / trie)")
        if bo_sort is not None:
            plt.plot(bo_sort["n"], bo_sort["temps_s"], marker="s", label="TriBulleOpt (meilleur cas / trie)")
            theo = courbe_theorique(bo_sort["n"], bo_sort["temps_s"], "n")
            if theo is not None:
                plt.plot(bo_sort["n"], theo, linestyle="--", color="gray", label="Theorique O(n)")

        plt.title("Tri a bulles vs Tri a bulles optimise (meilleur cas)")
        plt.xlabel("Taille du tableau (n)")
        plt.ylabel("Temps d'execution (secondes)")
        plt.grid(True)
        plt.legend()
        sauvegarder("tri_bulles_meilleur_cas.png")


def graphe_tri_gnome():
    """Trace le temps d'execution du Tri Gnome selon le type de donnees."""
    g_rand = charger_csv("gnome_rand.csv")
    g_sort = charger_csv("gnome_sorted.csv")
    g_rev = charger_csv("gnome_reverse.csv")
    if all(df is None for df in (g_rand, g_sort, g_rev)):
        return

    plt.figure(figsize=(10, 6))
    if g_rand is not None:
        plt.plot(g_rand["n"], g_rand["temps_s"], marker="o", label="TriGnome (aleatoire)")
    if g_sort is not None:
        plt.plot(g_sort["n"], g_sort["temps_s"], marker="s", label="TriGnome (meilleur cas / trie)")
    if g_rev is not None:
        plt.plot(g_rev["n"], g_rev["temps_s"], marker="^", label="TriGnome (pire cas / inverse)")
        theo = courbe_theorique(g_rev["n"], g_rev["temps_s"], "n2")
        if theo is not None:
            plt.plot(g_rev["n"], theo, linestyle="--", color="gray", label="Theorique O(n^2)")

    plt.title("Tri Gnome : Temps d'execution en fonction de n")
    plt.xlabel("Taille du tableau (n)")
    plt.ylabel("Temps d'execution (secondes)")
    plt.grid(True)
    plt.legend()
    sauvegarder("tri_gnome.png")


def graphe_tri_distribution():
    """Trace TriBase en fonction de n, puis en fonction de k (n fixe)."""
    d_rand = charger_csv("distribution_rand.csv")
    d_sort = charger_csv("distribution_sorted.csv")
    d_rev = charger_csv("distribution_reverse.csv")

    if any(df is not None for df in (d_rand, d_sort, d_rev)):
        plt.figure(figsize=(10, 6))
        if d_rand is not None:
            plt.plot(d_rand["n"], d_rand["temps_s"], marker="o", label="TriBase (aleatoire)")
            theo = courbe_theorique(d_rand["n"], d_rand["temps_s"], "n")
            if theo is not None:
                plt.plot(d_rand["n"], theo, linestyle="--", color="gray", label="Theorique O(k*n) ~ O(n)")
        if d_sort is not None:
            plt.plot(d_sort["n"], d_sort["temps_s"], marker="s", label="TriBase (trie)")
        if d_rev is not None:
            plt.plot(d_rev["n"], d_rev["temps_s"], marker="^", label="TriBase (inverse)")

        plt.title("Tri par distribution (base) : Temps d'execution en fonction de n")
        plt.xlabel("Taille du tableau (n)")
        plt.ylabel("Temps d'execution (secondes)")
        plt.grid(True)
        plt.legend()
        sauvegarder("tri_distribution_n.png")

    chemin_k = os.path.join(BASE_DIR, "distribution_radix_k.csv")
    if os.path.exists(chemin_k):
        df_k = lire_csv(chemin_k).sort_values(by="k")
        if not df_k.empty:
            plt.figure(figsize=(10, 6))
            plt.plot(df_k["k"], df_k["temps_s"], marker="o", color="purple", label="TriBase (n = 1 000 000)")
            theo_k = courbe_theorique(df_k["k"], df_k["temps_s"], "n")
            if theo_k is not None:
                plt.plot(df_k["k"], theo_k, linestyle="--", color="gray", label="Theorique O(k)")
            plt.title("Tri par distribution (base) : Temps d'execution en fonction de k")
            plt.xlabel("Nombre de chiffres (k)")
            plt.ylabel("Temps d'execution (secondes)")
            plt.grid(True)
            plt.legend()
            sauvegarder("tri_distribution_k.png")
    else:
        print("[INFO] Fichier manquant (ignore) : distribution_radix_k.csv")


def graphe_tri_rapide():
    """Trace TriRapide en cas moyen et (si disponible) aux cas extremes."""
    r_rand = charger_csv("rapide_rand.csv")
    if r_rand is not None:
        plt.figure(figsize=(10, 6))
        plt.plot(r_rand["n"], r_rand["temps_s"], marker="o", color="blue", label="TriRapide (aleatoire)")
        theo = courbe_theorique(r_rand["n"], r_rand["temps_s"], "nlogn")
        if theo is not None:
            plt.plot(r_rand["n"], theo, linestyle="--", color="red", label="Theorique O(n log n)")
        plt.title("Tri rapide : Temps d'execution en fonction de n (cas moyen)")
        plt.xlabel("Taille du tableau (n)")
        plt.ylabel("Temps d'execution (secondes)")
        plt.grid(True)
        plt.legend()
        sauvegarder("tri_rapide.png")

    r_sort = charger_csv("rapide_sorted.csv")
    r_rev = charger_csv("rapide_reverse.csv")
    if r_sort is not None or r_rev is not None:
        plt.figure(figsize=(10, 6))
        if r_sort is not None:
            plt.plot(r_sort["n"], r_sort["temps_s"], marker="s", label="TriRapide (trie - pivot 1er elt)")
        if r_rev is not None:
            plt.plot(r_rev["n"], r_rev["temps_s"], marker="^", label="TriRapide (inverse - pivot 1er elt)")
            theo2 = courbe_theorique(r_rev["n"], r_rev["temps_s"], "n2")
            if theo2 is not None:
                plt.plot(r_rev["n"], theo2, linestyle="--", color="gray", label="Theorique O(n^2)")
        plt.title("Tri rapide : Comportement au pire cas (tableaux tries / inverses)")
        plt.xlabel("Taille du tableau (n)")
        plt.ylabel("Temps d'execution (secondes)")
        plt.grid(True)
        plt.legend()
        sauvegarder("tri_rapide_pire_cas.png")


def graphe_tri_tas():
    """Trace TriParTas selon les differents types de donnees."""
    t_rand = charger_csv("tas_rand.csv")
    t_sort = charger_csv("tas_sorted.csv")
    t_rev = charger_csv("tas_reverse.csv")
    if all(df is None for df in (t_rand, t_sort, t_rev)):
        return

    plt.figure(figsize=(10, 6))
    if t_rand is not None:
        plt.plot(t_rand["n"], t_rand["temps_s"], marker="o", label="TriParTas (aleatoire)")
        theo = courbe_theorique(t_rand["n"], t_rand["temps_s"], "nlogn")
        if theo is not None:
            plt.plot(t_rand["n"], theo, linestyle="--", color="gray", label="Theorique O(n log n)")
    if t_sort is not None:
        plt.plot(t_sort["n"], t_sort["temps_s"], marker="s", label="TriParTas (trie)")
    if t_rev is not None:
        plt.plot(t_rev["n"], t_rev["temps_s"], marker="^", label="TriParTas (inverse)")

    plt.title("Tri par tas : Temps d'execution en fonction de n")
    plt.xlabel("Taille du tableau (n)")
    plt.ylabel("Temps d'execution (secondes)")
    plt.grid(True)
    plt.legend()
    sauvegarder("tri_tas.png")


def graphe_comparaison(courbes, titre, nom_png):
    """Trace plusieurs algorithmes sur un meme graphe."""
    series = []
    for fichier, algo, etiquette, marqueur in courbes:
        df = charger_csv(fichier, algo)
        if df is not None:
            series.append((df, etiquette, marqueur))
    if not series:
        return

    plt.figure(figsize=(10, 6))
    for df, etiquette, marqueur in series:
        plt.plot(df["n"], df["temps_s"], marker=marqueur, label=etiquette)
    plt.title(titre)
    plt.xlabel("Taille du tableau (n)")
    plt.ylabel("Temps d'execution (secondes)")
    plt.grid(True)
    plt.legend()
    sauvegarder(nom_png)


def graphes_comparatifs():
    tous_alea = [
        ("bulles_rand.csv", "TriBulle", "TriBulle", "o"),
        ("bulles_rand.csv", "TriBulleOpt", "TriBulleOpt", "s"),
        ("gnome_rand.csv", "TriGnome", "TriGnome", "^"),
        ("distribution_rand.csv", "TriBase", "TriBase", "D"),
        ("rapide_rand.csv", "TriRapide", "TriRapide", "v"),
        ("tas_rand.csv", "TriParTas", "TriParTas", "P"),
    ]
    quadratiques_alea = tous_alea[:3]
    rapides_alea = tous_alea[3:]

    graphe_comparaison(
        tous_alea,
        "Comparaison globale des algorithmes de tri (tableaux aleatoires)",
        "comparaison_globale_alea.png",
    )
    graphe_comparaison(
        quadratiques_alea,
        "Comparaison des tris quadratiques O(n^2) (tableaux aleatoires)",
        "comparaison_quadratiques_alea.png",
    )
    graphe_comparaison(
        rapides_alea,
        "Comparaison des tris rapides : TriBase, TriRapide, TriParTas (aleatoire)",
        "comparaison_rapides_alea.png",
    )
    graphe_comparaison(
        [
            ("bulles_sorted.csv", "TriBulle", "TriBulle", "o"),
            ("bulles_sorted.csv", "TriBulleOpt", "TriBulleOpt", "s"),
            ("gnome_sorted.csv", "TriGnome", "TriGnome", "^"),
            ("distribution_sorted.csv", "TriBase", "TriBase", "D"),
            ("rapide_sorted.csv", "TriRapide", "TriRapide", "v"),
            ("tas_sorted.csv", "TriParTas", "TriParTas", "P"),
        ],
        "Comparaison des algorithmes au meilleur cas (tableaux deja tries)",
        "comparaison_meilleur_cas.png",
    )
    graphe_comparaison(
        [
            ("bulles_reverse.csv", "TriBulle", "TriBulle", "o"),
            ("bulles_reverse.csv", "TriBulleOpt", "TriBulleOpt", "s"),
            ("gnome_reverse.csv", "TriGnome", "TriGnome", "^"),
            ("distribution_reverse.csv", "TriBase", "TriBase", "D"),
            ("rapide_reverse.csv", "TriRapide", "TriRapide", "v"),
            ("tas_reverse.csv", "TriParTas", "TriParTas", "P"),
        ],
        "Comparaison des algorithmes au pire cas (tableaux inverses)",
        "comparaison_pire_cas.png",
    )


if __name__ == "__main__":
    graphe_tri_bulles()
    graphe_tri_gnome()
    graphe_tri_distribution()
    graphe_tri_rapide()
    graphe_tri_tas()
    graphes_comparatifs()
