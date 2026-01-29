#include "dicts.h"
#include <stdbool.h>

const int nb_dicts_vicc = 0;

void diagonales (int grille[64], int joueur, int dcl, int dlg, int i, int tab[64]);
void coup_possibles (int grille[64], int joueur, int tab[64]);
void heuristique (int grille[64], int joueur, int tab[64], int h[64]);
int s (int grille [64], int joueur, int h[64]);
int strategie_mela (int grille[64], int joueur, dict **tab_dicts, int nb_dicts);