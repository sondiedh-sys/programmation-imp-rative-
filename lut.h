#ifndef LUT_H
#define LUT_H


#include "pixels.h" 

typedef struct lut{
    int n;  // Nombre de valeurs dans la LUT
    byte *values; // valeurs de la lut
} lut;




lut create_lut(int size);


void clean_lut(lut *l);


picture appli_lut(picture p, lut l);


#endif 