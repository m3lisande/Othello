#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include "dicts.h"

/*void afficher_ligne_sep(int n){
    printf("\n ");
    for (int i=0; i<n; i++){
        printf("--");
        }
        printf("+\n");
    }
*/
int s (int grille [64], int joueur, int h[64]){
    int max = (-1); 
    if (h[0]==10){return 0;}
    if (h[7]==10){return 0;}
    if (h[56]==10){return 0;}
    if (h[63]==10){return 0;}
    for (int i = 0; i<8; i++){
        if (h[i] == 3){return i;}
    }
    for (int i = 0; i<8; i++){
        if (h[8*i]== 3){return 8*i;}}
    for (int i = 0; i<8; i++){
        if (h[7+(i*8)]==3) {
            return 7+(i*8);
        }
    }
    for (int i=0; i<64; i++){
        if (h[i] == 1){return i;}
    }
}

int strategie_mela (int grille[64], int joueur, dict **tab_dicts, int nb_dicts ){
    int tab[64] = {0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0};
    int h[64] = {0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,0};

    coup_possibles(grille, joueur, tab);
    heuristique(grille, joueur, tab, h);
    int st = s (grille, joueur, h); 
    free (tab); 
    free (h);
    return s;
 
}

//prend une grille,le joueur a jouer et renvoie une grille de 64 vrai, faux des coups possibles a jouer 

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



void heuristique (int grille[64], int joueur, int tab[64], int h[64]){
    for (int i = 0; i<64; i++){
        if (tab[i]==0) {
            h[i] = (-1);
        }
        else {h[i]=1;}
    }
    for (int i = 0; i<8; i++){
        if (tab[i]==1) {
            h[i] = 3;
        }
    }
    for (int i = 0; i<8; i++){
        if (tab[8*i]==1) {
            h[8*i] = 3;
        }
    }
    for (int i = 0; i<8; i++){
        if (tab[7+(i*8)]==1) {
            h[7+(i*8)] = 3;
        }
    }
    for (int i = 0; i<8; i++){
        if (tab[56+i]==1) {
            h[56+i] = 3;
        }
    }
    if (tab[0]==1) {
        h[0] = 10; 
    }
    if (tab[7]==1) {
        h[7] = 10; 
    }
    if (tab[56]==1) {
        h[56] = 10; 
    }
    if (tab[63]==1) {
        h[63] = 10; 
    }


}
/*
void affichert(int * tab){
    for (int i = 0; i<8; i++){
        for (int j = 0; j<8; j++){
            if (tab[8*i+j]==1) {printf("|1");}
            else {printf("|0");}
        }
        afficher_ligne_sep(8);
    }
}


*/
