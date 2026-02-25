#include <stdlib.h>
#include <stdio.h>
#include "pictures.h"


int main(int argc, char** argv) {
    
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.pgm inpout.ppm\n", argv[0]);
        return 1;
    }

    picture picture_pgm = read_picture(argv[1]);  //Lenna_gray.pgm
    picture picture_ppm = read_picture(argv[2]);   //Lenna_color.ppm
    picture p;
    
   
    //Lenna_gray_convert_color.ppm
    p=convert_to_color_picture(picture_pgm);  
    create_image(argv,p,"convert_color",p_gray);

    //Lenna_color_convert_gray.pgm
    p=convert_to_gray_picture(picture_ppm);  
    create_image(argv,p,"convert_gray",p_color);

    picture *composantes=split_picture(picture_ppm); 
    create_image(argv,composantes[0],"red",p_color); //Lenna_color_red.pgm
    create_image(argv,composantes[1],"green",p_color); //Lenna_color_green.pgm
    create_image(argv,composantes[2],"blue",p_color); //Lenna_color_blue.pgm
    free(composantes); //on libère la mémoire

    //Lenna_gray_brighten.pgm 
    p=brighten_picture(picture_pgm,1.5);  
    create_image(argv,p,"brighten",p_gray);

    //Lenna_color_brighten.pgm
    p=brighten_picture(picture_ppm,1.5);  
    create_image(argv,p,"brighten",p_color);

    //BONUS :Lenna_color_brighten_lut.pgm
    p=brighten_picture_lut(picture_ppm,1.5);  
    create_image(argv,p,"brighten_lut",p_color);

    //Lenna_gray_melted.pgm
    p=melt_picture(picture_pgm,picture_pgm.l*picture_pgm.h*picture_pgm.nbc*5); 
    create_image(argv,p,"melted",p_gray);

    //Lenna_color_melted.pgm
    p=melt_picture(picture_ppm,picture_ppm.l*picture_ppm.h*picture_ppm.nbc*5); 
    create_image(argv,p,"melted",p_color);

    //Lenna_gray_inverse.pgm
    p=inverse_picture(picture_pgm); 
    create_image(argv,p,"inverse",p_gray);

    //Lenna_color_inverse.ppm
    p=inverse_picture(picture_ppm); 
    create_image(argv,p,"inverse",p_color);

    //Lenna_gray_dynamic.pgm
    p=normalize_dynamic_picture(picture_pgm); 
    create_image(argv,p,"dynamic",p_gray);

    //Lenna_color_dynamic.ppm
    composantes=split_picture(picture_ppm); //on commence par diviser ses composantes
    picture red=normalize_dynamic_picture(composantes[0]);
    picture green=normalize_dynamic_picture(composantes[1]);
    picture blue=normalize_dynamic_picture(composantes[2]);

    p=merge_picture(red,green,blue); //on recompose l'image
    create_image(argv,p,"dynamic",p_color);
        //on libère la mémoire
    clean_picture(&composantes[0]);clean_picture(&composantes[1]);clean_picture(&composantes[2]);
    clean_picture(&red);clean_picture(&green);clean_picture(&blue);
    free(composantes);

    //Lenna_gray_levels.pgm
    p=set_levels_picture(picture_pgm,8);
    create_image(argv,p,"levels",p_gray);

    //Lenna_color_levels.ppm
    p=set_levels_picture(picture_ppm,8);
    create_image(argv,p,"levels",p_color);

    //Lenna_gray_smaller_nearest.pgm
    p=resample_picture_nearest(picture_pgm, picture_pgm.l/1.36, picture_pgm.h/1.36);
    create_image(argv,p,"smaller_nearest",p_gray);

    //Lenna_color_smaller_nearest.ppm
    p=resample_picture_nearest(picture_ppm, picture_ppm.l/1.36, picture_ppm.h/1.36);
    create_image(argv,p,"smaller_nearest",p_color);

    //Lenna_gray_smaller_bilinear.pgm
    p=resample_picture_bilinear(picture_pgm, picture_pgm.l/1.36, picture_pgm.h/1.36);
    create_image(argv,p,"smaller_bilinear",p_gray);

    //Lenna_color_smaller_bilinear.ppm
    p=resample_picture_bilinear(picture_ppm, picture_ppm.l/1.36, picture_ppm.h/1.36);
    create_image(argv,p,"smaller_bilinear",p_color);

    //Lenna_gray_larger_nearest.pgm
    p=resample_picture_nearest(picture_pgm, picture_pgm.l*1.36, picture_pgm.h*1.36);
    create_image(argv,p,"larger_nearest",p_gray);

    //Lenna_color_larger_nearest.ppm
    p=resample_picture_nearest(picture_ppm, picture_ppm.l*1.36, picture_ppm.h*1.36);
    create_image(argv,p,"larger_nearest",p_color);

    //Lenna_gray_larger_bilinear.pgm
    p=resample_picture_bilinear(picture_pgm, picture_pgm.l*1.36, picture_pgm.h*1.36);
    create_image(argv,p,"larger_bilinear",p_gray);

    //Lenna_color_larger_bilinear.ppm
    p=resample_picture_bilinear(picture_ppm, picture_ppm.l*1.36, picture_ppm.h*1.36);
    create_image(argv,p,"larger_bilinear",p_color);

    //Lenna_gray_difference.pgm
    picture larger_nearest=resample_picture_nearest(picture_pgm, picture_pgm.l*1.36, picture_pgm.h*1.36);
    picture larger_bilinear=resample_picture_bilinear(picture_pgm, picture_pgm.l*1.36, picture_pgm.h*1.36);
    
    p=normalize_dynamic_picture(difference(larger_nearest,larger_bilinear));
    create_image(argv,p,"difference",p_gray);
    clean_picture(&larger_nearest);clean_picture(&larger_bilinear);


    //Lenna_color_difference.ppm
    larger_nearest=resample_picture_nearest(picture_ppm, picture_ppm.l*1.36, picture_ppm.h*1.36);
    larger_bilinear=resample_picture_bilinear(picture_ppm, picture_ppm.l*1.36, picture_ppm.h*1.36);
    
    p=normalize_dynamic_picture(difference(larger_nearest,larger_bilinear));
    create_image(argv,p,"difference",p_color);
    clean_picture(&larger_nearest);clean_picture(&larger_bilinear);


    //Lenna_gray_product.pgm
    picture masque=read_picture("Lenna_BW.pgm");
    unsigned int hauteur,largeur;
    if(masque.h!=picture_pgm.h) hauteur=picture_pgm.h; else hauteur=masque.h;
    if(masque.l!=picture_pgm.l) largeur=picture_pgm.l; else largeur=masque.l;
    picture resize_masque=resample_picture_bilinear(masque,largeur,hauteur);

    p=mult_picture(masque,picture_pgm);
    create_image(argv,p,"product",p_gray);

    

    //Lenna_color_product.ppm
    picture masque_color=convert_to_color_picture(masque); //on convertit le masque en image couleurs pour faire la différence avec une image couleurs
    if(masque.h!=picture_pgm.h) hauteur=picture_ppm.h; else hauteur=masque.h;
    if(masque.l!=picture_pgm.l) largeur=picture_ppm.l; else largeur=masque.l;
    picture resize_masque_color=resample_picture_bilinear(masque_color,largeur,hauteur);

    p=mult_picture(resize_masque_color,picture_ppm);
    create_image(argv,p,"product",p_color);


    //Lenna_gray_mixture.pgm
    picture inverse=inverse_picture(picture_pgm);
    p=mix_picture(inverse,picture_pgm,resize_masque);
    create_image(argv,p,"mixture",p_gray);
    clean_picture(&inverse); //on libère l'image inversée

    //Lenna_color_mixture.ppm
    picture inverse_color=inverse_picture(picture_pgm);
    p=mix_picture(inverse_color,picture_ppm,resize_masque_color);
    create_image(argv,p,"mixture",p_color);
    clean_picture(&inverse_color); //on libère l'image inversée

    //on libère le reste de la mémoire
    clean_picture(&resize_masque); 
    clean_picture(&resize_masque_color);
    clean_picture(&masque);
    clean_picture(&masque_color);
    
    clean_picture(&picture_pgm);
    clean_picture(&picture_ppm);

    
   
    return 0;
}
