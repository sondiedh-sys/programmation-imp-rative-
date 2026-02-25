#include<stdlib.h>
#include<stdio.h>
#include "lut.h"

//copiée de pictures.c 
picture copy_picture2(picture p){
    picture p2;
    p2.h=p.h;p2.l=p.l;p2.nbc=p.nbc;
    pixel *tableau2=malloc(p2.l*p2.h*p2.nbc*sizeof(pixel));
    if (tableau2==NULL) {
        fprintf(stderr, "échec d'allocation mémoire pour les pixels.\n");
        exit(2);
    }

    for(int i=0;i<p2.l*p2.h*p2.nbc;i++){ //on boucle pour copier les données
        tableau2[i]=p.image[i];

    }
    
    p2.image=tableau2;
    return p2;
}
/*
@require 
- taille entrée supérieure à 0.

@assigns 
- Alloue la mémoire nécéssaire pour les valeurs de la LUT.

@ensure 
- Renvoie une LUT initialisée avec une taille de `size`.
- Si la taille est invalide ou si l'allocation échoue, un message d'erreur est affiché et le programme se termine.
 
*/
lut create_lut(int size){
    if (size<0 || size>256) {
        fprintf(stderr,"Erreur dans create_lut() :n exige : 0 < taille de la LUT  .\n");
        exit(2);
    }
    lut l;
    l.n=size;

    pixel *valeurs=malloc(l.n*sizeof(pixel));
    if (valeurs==NULL) {
        fprintf(stderr, "Erreur dans create_lut(): échec d'allocation mémoire pour les valeurs de la LUT.\n");
        exit(2);
    }
    l.values=valeurs;
    return l;
}


/*
@require 
- LUT existe (ses valeurs son bien alloué).

@assigns 
- libère la mémoire utilisée pour la LUT.

@ensure 
- vide la LUT si elle n'est pas déjà vide : libère la mémoire et remet la taille à 0.
- affiche un message d'erreur et sort du programme sinon.
*/

void clean_lut(lut *l){
    if(l->n==0){fprintf(stderr,"Erreur dans clean_lut() : LUT déjà vide\n");exit(2);}
 
    l->n=0;
    free(l->values);
}

/*
@require 
- LUT existe (ses valeurs son bien alloué) et est de taille 256.
- l'image existe.

@assigns
- Alloue la mémoire nécessaire pour l'image renvoyée (lors de la copie de l'image).

@ensure 
- Applique la LUT à l'image si la LUT n'est pas vide.
- affiche un message d'erreur et sort du programme sinon.
*/
picture appli_lut(picture p, lut l){ 
    
    if(l.n==0){fprintf(stderr,"Erreur dans appli_lut() : LUT vide\n");exit(2);}
    
    picture p2=copy_picture2(p); 
    
    
    for(int i=0;i<p2.h*p2.l*p2.nbc;i++){ 
        //on remplace chaque pixels
        
        p2.image[i]=l.values[p2.image[i]*l.n/255]; 
    }
    
    
    return p2;
}


