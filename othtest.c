#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include "dicts.h"

void afficher_ligne_sep(int n){
    printf("\n ");
    for (int i=0; i<n; i++){
        printf("--");
        }
        printf("+\n");
    }


void diagonales (int grille[64], int joueur, int dcl, int dlg, int i, int tab[64]){
    int lgn = i/8; 
    int cln = i % 8;
    if ((lgn < 6) && (cln<6) && (cln>1) && (lgn>1) && (grille[i+dcl+dlg] == 3 - joueur)){
        int dlgn = dcl;
        int dcln = dlg;
        while ((lgn+dlgn>0) && (cln+dcln>0) && (lgn + dlgn< 7) && ((cln + dcln)<7) && (grille[i+dcln +dlgn] == 3 - joueur)){
            dlgn = dlgn + dcl;
            dcln = dcln +dlg; 
        }
        if ((lgn+dlgn<64) && (lgn+dlgn>0) && (cln+dcln<8) && (cln+dcln>0) && (grille[i+dcln+dlgn] == joueur)){
            tab[i] = 1;
        }
    }
           
}


void coup_possibles (int grille[64], int joueur, int tab[64]){
    //int* tab = malloc(64* sizeof(*tab));

    //printf("tab intiliasee");
    for (int i= 0; i<64; i++){
        if (grille[i] == 0) {
            //if (i=34){printf("___ ds la  if 34");}
            int lgn = i/8; 
            int cln = i % 8; 
            //lignes - test a droite
            if ((cln < 6) && (grille[i+1] == 3 - joueur)){
                // j - incrementeur sur les colonnes
                int j = 1;
                while (((cln + j)< 7) && (grille[i+j] == 3 - joueur)){
                    j ++;
                }
                
                // i+j premiere position ou il n y a pas l adversaire
                if (((cln + j)<8) && (grille[i+j] == joueur)){
                    tab[i] = 1;
                }
            }
            //lignes -test a gauche
            if ((cln > 1) && (grille[i-1] == 3 - joueur)){
                // j - incrementeur sur les colonnes
                int j = 1;
                while (((cln - j)> 0) && (grille[i-j] == 3 - joueur)){
                    j ++;
                }
                // i-j-1 premiere position ou il n y a pas l adversaire
                if (((cln - j)>=0) && (grille[i-j] == joueur)){
                    tab[i] = 1;
                }
            }
            
            //colonnes -test en haut
            if ((lgn > 1) && (grille[i-8] == 3 - joueur)){
                // j - incrementeur sur lignes (mult par 8 a chaque fois)
                int j = 8;
                while (((lgn - j)> 0) && (grille[i-j] == 3 - joueur)){
                    j = j + 8;
                }
                // i-j-8 premiere position ou il n y a pas l adversaire
                if (((lgn - j)>=0) && (grille[i-j] == joueur)){
                    tab[i] = 1;
                }
            }
            //colonnes -test en bas
            if ((lgn < 6) && (grille[i+8] == 3 - joueur)){
                // j - incrementeur sur lignes (mult par 8 a chaque fois)
                int j = 8;
                while (((lgn + j)< 7) && (grille[i+j] == 3 - joueur)){
                    j = j + 8;
                }
                // i-j+8 premiere position ou il n y a pas l adversaire
                if (((lgn + j)<64) && (grille[i+j] == joueur)){
                    tab[i] = 1;
                }
            }
            //diagonale -test en bas gauche
            //dcln = +1
            //clgn = +8
            diagonales (grille, joueur, 1, 8, i,tab);
            diagonales (grille, joueur, (-1), 8, i,tab);
            diagonales (grille, joueur, 1, (-8), i,tab);
            diagonales (grille, joueur, (-1), (-8), i,tab);
            
        }
        
    }
}

void affichert(int * tab){
    for (int i = 0; i<8; i++){
        for (int j = 0; j<8; j++){
            if (tab[8*i+j]==1) {printf("|1");}
            else {printf("|0");}
        }
        afficher_ligne_sep(8);
    }
}

int main (void){
    int tab[64] = {0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0};
    affichert(tab);
}