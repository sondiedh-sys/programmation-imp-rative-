
#ifndef PIXELS_H
#define PIXELS_H

#include <stdlib.h>


enum c_couleur {  
    RED= 0,
    GREEN= 1,
    BLUE= 2,
    GRAY=0,
};

typedef unsigned char byte;


typedef unsigned char pixel;

typedef struct picture {
    int h; //hauteur 
    int l; // largeur
    int nbc; //nombre de cannaux
    pixel* image; 
} picture;



byte lecturebyte(picture p,int i,int j,enum c_couleur couleur);

void modifierbyte(picture *p,int i,int j,enum c_couleur couleur,byte value);

#endif