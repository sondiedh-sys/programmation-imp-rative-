#ifndef PICTURES_H
#define PICTURES_H

#include "pixels.h"


#define MAX_BYTE "255" 



picture read_picture(char* filename);
int write_picture(picture p, char* filename);

// Gestion des images


picture create_picture(unsigned int width, unsigned int height, unsigned int channels);
void clean_picture(picture * p);
picture copy_picture(picture p);
int is_gray_picture(picture p);
int is_color_picture(picture p);
void info_picture(picture p);
picture convert_to_color_picture(picture p);
picture convert_to_gray_picture(picture p);
picture * split_picture(picture p);
picture merge_picture(picture red, picture green, picture blue);

//  Manipulation directe des valeurs des pixels


picture brighten_picture(picture p, double factor);
picture melt_picture(picture p, int number);


// Utilisation de LUT

picture inverse_picture(picture p);
picture normalize_dynamic_picture(picture p);
picture set_levels_picture(picture p, byte nb_levels);
picture brighten_picture_lut(picture p, double factor); //bonus


//Opération arithmétiques sur les images

picture difference(picture p1,picture p2);
picture mult_picture(picture p1,picture p2);
picture mix_picture(picture p1, picture p2, picture p3);

/////////////////  Re-échantillonnage d’images


picture resample_picture_nearest(picture image, unsigned int width, unsigned int height);
picture resample_picture_bilinear(picture image, unsigned int width, unsigned int height);


/////////////////  faciliter la creation de l'image
enum image_type{  
    p_color= 2,
    p_gray= 1,
};
void create_image(char **argv,picture p,char *ajout_nom,enum image_type type);
  


#endif 
