#include <stdlib.h>

#include <stdio.h>

#include <string.h>

#include "pictures.h"
#include "lut.h"
#include "filename.h"



/*
@require  
-le fichier entré en paramètre existe et est au format ppm ou pgm.
-les dimensions indiquée dans l'entête doivent être positives.
-La valeur maximale d’un pixel dans l’en-tête doit être 255.

@assigns 
- Alloue de la mémoire pour stocker les pixels de l’image.
 
@ensure 
-renvoie l'image associée au fichier entré
- En cas d’erreur (fichier invalide, allocation mémoire échouée, dimensions incorrectes, etc.), le programme se termine avec un message d'erreur.
 
*/  


picture read_picture(char* filename){
    FILE* f= fopen(filename, "r");

    if (f == NULL) {
        fprintf(stderr, "le fichier %s n'existe pas.\n", filename);
        exit(2);
    }

    char buffer[128];
    int largeur, hauteur,nb_canneaux;
    pixel* tableau= NULL;

    fgets(buffer, 128, f);
    if (! strcmp(buffer, "P6\n")) nb_canneaux=3;  
    else if( ! strcmp(buffer, "P5\n") ) nb_canneaux=1;
    else {perror("Le fichier n'est ni PPM ni PGM.\n");exit(2);}
    
    fgets(buffer, 128, f);
    while(! strncmp(buffer,"#",1)) fgets(buffer, 128, f); //la boucle continue tant que l'on tombe sur une ligne de commentaires et s'arrete bien si le fichier est complet
    
    sscanf(buffer, "%d %d", &largeur, &hauteur); 
    if(largeur<=0 || hauteur <=0){perror("taille de l'image non comforme.\n");exit(2);}
    fgets(buffer, 128, f);

    while(! strncmp(buffer,"#",1)) fgets(buffer, 128, f); // en cas de lignes de commentaires, s'arrete à la 3eme ligne (qui contient la valeur max des pixels)

    if (strcmp(buffer, MAX_BYTE)==0) {perror("La valeur max d'un pixel n'est pas 255.\n");exit(2);}
    while(! strncmp(buffer,"#",1)) fgets(buffer, 128, f); //on reboucle pour arriver jus'quau tableau de pixels

    tableau= malloc(largeur*hauteur*nb_canneaux*sizeof(pixel));
    if (tableau == NULL) {
        fprintf(stderr, "échec d'allocation mémoire pour les pixels.\n");
        fclose(f);
        exit(2);
    }


    size_t taille_pixels=largeur*hauteur*nb_canneaux;
    size_t taille_image=fread(tableau, sizeof(pixel), largeur*hauteur * nb_canneaux, f);
    
    if(taille_pixels!=taille_image){
        perror("les dimensions sont mal indiquée: image plus petite que prévue.\n");
        fclose(f);
        free(tableau);
        exit(2);
    }
    
    fclose(f);

    picture p;
    p.l=largeur;p.h=hauteur;p.nbc=nb_canneaux;p.image=tableau; //on remplie l'image
    return p;
}

/*
@requires 
- p existe : (sera repris dans les autres fonctions)
  - `p.l` et `p.h` (largeur et hauteur) doivent être des entiers positifs.
  - `p.nbc` doit être 1 (pour une image en niveaux de gris) ou 3 (pour une image en couleur).
  - `p.image` doit pointer vers un tableau alloué contenant les pixels de l'image.
- `filename` doit être un chemin valide, avec une extension appropriée (.pgm pour PGM, .ppm pour PPM).

@assigns 
- Crée ou écrase un fichier nommé `filename` dans le système de fichiers.
- Écrit les données de l'image dans ce fichier.

@ensure 
- Retourne 0 si l'opération s'est déroulée avec succès.
- Retourne 1 en cas d'erreur, notamment :
  - Si l'ouverture ou l'écriture du fichier échoue.
  - Si l'extension du fichier ne correspond pas au type d'image.
  - Si la fermeture du fichier échoue.
*/

int write_picture(picture p, char* filename){
    FILE* f = fopen(filename, "wb");
    if (f == NULL) {
        fprintf(stderr, "le fichier %s n'existe pas.\n", filename);
        return 1;
    }

    char *extension=ext_from_path(filename); //l'extension
    if (extension == NULL) {
        fprintf(stderr, " extension introuvable.\n");
        fclose(f);
        return 1; // Retourner 1 si l'extension n'est pas trouvée
    }
    

    if(strcmp(extension,"pgm")==0 && p.nbc==1) fprintf(f, "P5\n%d %d\n255\n", p.l, p.h); //cas fichier PGM
    
    else if(strcmp(extension,"ppm")==0 && p.nbc==3) fprintf(f, "P6\n%d %d\n255\n", p.l, p.h); //cas fichier PPM
    
    else {
        printf("l'extension de %s correspond pas à l'image",filename);
        exit(2);
        } //cas où l'extension ne correspond pas à l'image;

    size_t taille_pixels=p.l * p.h * p.nbc;
    size_t taille_ecrite=fwrite(p.image, sizeof(pixel), p.l * p.h *p.nbc, f);


    if (taille_ecrite != taille_pixels) {
        if (taille_ecrite == 0) {
            perror("echec d'écriture");
        } else {
            perror("echec d'écriture de toutes les données");
        }
        fclose(f);
        return 1; 
    }

    if (fclose(f) != 0) {
        perror("Erreur lors de la fermeture du fichier");
        return 1; 
    }
    return 0;
}


///////////////// Gestion des images

/*
@require
- `width` et `height` doivent être des entiers strictement positifs.
- `channels` doit être égal à 1 (image en niveaux de gris) ou 3 (image en couleur).

@assigns 
- Alloue de la mémoire pour un tableau de pixels.

@ensure 
- Retourne une structure `picture` correctement initialisée avec :
  - `l` et `h` correspondant à `width` et `height`.
  - `nbc` égal à `channels`.
  - `image` pointant vers un tableau alloué pour contenir les pixels.
- En cas de données invalides (`width`, `height`, ou `channels`) ou d’échec d’allocation mémoire, le programme se termine avec un message d'erreur.

*/

picture create_picture(unsigned int width,unsigned int height,unsigned int channels){
    if (width<1 || height<1 || (channels!=3 && channels!=1)) {
        fprintf(stderr,"Erreur dans create_picture() :donnée invalides pour la création de l'image.\n");
        exit(2);
    }
    picture p;
    p.l=width;
    p.h=height;
    p.nbc=channels;

    pixel *tableau=malloc(p.l*p.h*p.nbc*sizeof(pixel));
    if (tableau==NULL) {
        fprintf(stderr,"Erreur dans create_picture() :échec d'allocation mémoire pour les pixels.\n");
        exit(2);
    }
    p.image=tableau;
    return p;
}

/*
@require 
- l'image p existe.

@assigns 
- Libère la mémoire allouée pour le tableau de pixels pointé par `p->image`.
- Réinitialise les champs de la structure `picture` à des valeurs neutres :
  - `p->image` devient `NULL`.
  - `p->l`, `p->h` et `p->nbc` sont mis à 0.

@ensure 
- La mémoire précédemment utilisée par `p->image` est libérée.
- La structure `picture` pointée par `p` est réinitialisée, ne contenant plus de données valides.

*/
void clean_picture(picture * p){
    free(p->image);
    p->image=NULL;
    p->l=0;
    p->h=0;
    p->nbc=0;
}


/*
@require 
- p existe.

@assigns
- Alloue de la mémoire pour un nouveau tableau de pixels (`tableau2`).
- Copie les données de `p.image` dans `tableau2`.
- Initialise une nouvelle structure `picture` `p2` avec les mêmes dimensions et le même nombre de canaux que `p`.

@ensure 
- Retourne une nouvelle structure `picture` `p2` qui contient une copie exacte de l'image de `p`.
- En cas d'échec d'allocation mémoire, le programme se termine avec un message d'erreur.

*/
picture copy_picture(picture p){
    picture p2;
    p2.h=p.h;p2.l=p.l;p2.nbc=p.nbc;
    pixel *tableau2=malloc(p2.l*p2.h*p2.nbc*sizeof(pixel));
    if (tableau2==NULL) {
        fprintf(stderr, "Erreur dans copy_picture() :échec d'allocation mémoire pour les pixels.\n");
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
- p existe

@assigns

@ensure
- Retourne 1 si l'image est vide, c'est-à-dire si :
  - La hauteur (`p.h`), la largeur (`p.l`) ou le nombre de canaux (`p.nbc`) est égal à 0,
  - Ou si `p.image` est `NULL`.
- Retourne 0 si l'image n'est pas vide, c'est-à-dire si toutes les dimensions et le tableau de pixels sont valides.

*/
int is_empty_picture(picture p){
    if (p.h==0 || p.l==0 || p.nbc==0 || p.image==NULL) return 1;
    return 0;
}

/*
@require 
- p existe.

@assigns

@ensure 
- Retourne 1 si l'image est en niveaux de gris, c'est-à-dire si `p.nbc` est égal à 1.
- Retourne 0 si l'image n'est pas en niveaux de gris (c'est-à-dire si `p.nbc` est différent de 1).

*/
int is_gray_picture(picture p){
    if (p.nbc==1) return 1;
    return 0;
}

/*
@require 
- p existe.

@assigns

@ensure 
- Retourne 1 si l'image est en couleur, c'est-à-dire si `p.nbc` est égal à 3.
- Retourne 0 si l'image n'est pas en couleur (c'est-à-dire si `p.nbc` est différent de 3).

*/
int is_color_picture(picture p){
    if (p.nbc==3) return 1;
    return 0;
}

/*
@require 
- p existe.

@assigns

@ensure 
- affiche les donnée de l'image.
*/
void info_picture(picture p){
    printf("%d X %d X %d\n",p.l,p.h,p.nbc);
}

/*
@require 
- p existe.
- p est non vide.

@assigns 
- Alloue de la mémoire pour une nouvelle image `p2`.

@ensure 
- Si l'image d'entrée est en niveaux de gris, une nouvelle image colorée (avec les mêmes dimensions) est renvoyée, chaque pixel en niveaux de gris étant dupliqué dans les trois canaux couleur.
- Si l'image d'entrée est déjà en couleur, une copie de celle-ci est renvoyée.
- En cas d'image vide, un message d'erreur est affiché et le programme se termine.

*/
picture convert_to_color_picture(picture p){
    if(is_empty_picture(p)){fprintf(stderr,"Erreur dans convert_to_color_picture() :image nulle, on ne peut la convertir\n");exit(2);}
   
    picture p2;
    if(is_gray_picture(p)){
        p2=create_picture(p.l,p.h,3);
        byte value;
        for(int i=0;i<p2.h;i++){
            for(int j=0;j<p2.l;j++){
                value=lecturebyte(p,i,j,GRAY); //on prend la valeur du byte
               
                modifierbyte(&p2,i,j,RED,value); //on la met dans les 3 composantes
                modifierbyte(&p2,i,j,GREEN,value);
                modifierbyte(&p2,i,j,BLUE,value);
            }
            
        } 
        
        return p2;         
    }
    else p2=copy_picture(p);
    return p2;
}

/*
@require 
- p existe.
- p est non vide.

@assigns 
- Alloue de la mémoire pour une nouvelle image `p2`.

@ensure 
- Si l'image d'entrée est en couleur, une nouvelle image en niveaux de gris est renvoyée, chaque pixel étant calculé à partir des composantes couleur en appliquant la formule standard de conversion.
- Si l'image d'entrée est déjà en niveaux de gris, une copie de celle-ci est renvoyée.
- En cas d'image vide, un message d'erreur est affiché et le programme se termine.

*/ 
picture convert_to_gray_picture(picture p){
    if(is_empty_picture(p)){fprintf(stderr,"Erreur dans convert_to_gray_picture() :image nulle, on ne peut la convertir\n");exit(2);}

    picture p2;
    
    if(is_color_picture(p)){
        byte value_gray;
        p2=create_picture(p.l,p.h,1);
        for(int i=0;i<p2.l;i++){
            for(int j=0;j<p2.h;j++){
                value_gray= 0.299*lecturebyte(p,i,j,RED)+ 0.587*lecturebyte(p,i,j,GREEN)+ 0.114*lecturebyte(p,i,j,BLUE);
                modifierbyte(&p2,i,j,GRAY,value_gray);
            }
            
        } 
         
    }
    else p2=copy_picture(p);
    return p2;
}

/*
@require 
- p existe.
- p non vide.

@assigns 
- Alloue de la mémoire pour un tableau `tab` contenant des structures `picture`.

@ensure 
- Si l'image d'entrée est en couleur, renvoie un tableau de trois images représentant chaque composante de couleur (rouge, vert, bleu) en niveaux de gris.
- Si l'image d'entrée est en niveaux de gris, renvoie un tableau contenant une copie de l'image.
- Si l'image est vide ou invalide, renvoie `NULL`.
*/ 
picture * split_picture(picture p){
    if(is_empty_picture(p)){fprintf(stderr,"Erreur dans split_picture() :image nulle, on ne peut la convertir\n");exit(2);}

    picture *tab;
    if(is_color_picture(p)){ //si l'image est bien en couleurs
        tab=malloc(3*sizeof(picture)); //tableau contenant les 3
        tab[0]=create_picture(p.l,p.h,1);
        tab[1]=create_picture(p.l,p.h,1);
        tab[2]=create_picture(p.l,p.h,1);
        for(int i=0;i<p.l;i++){
            for(int j=0;j<p.h;j++){
                modifierbyte(&tab[0],i,j,GRAY,lecturebyte(p,i,j,RED));
                modifierbyte(&tab[1],i,j,GRAY,lecturebyte(p,i,j,GREEN));
                modifierbyte(&tab[2],i,j,GRAY,lecturebyte(p,i,j,BLUE));
            }
            
        } 
        return tab;
    }
    else if(is_gray_picture(p)){ //sinon on renvoie un seul tableau contenant une copie
        tab=malloc(sizeof(picture));
        tab[0]=copy_picture(p);
        return tab;
    }
    else return NULL;
    
}


/*
@require 
- `red`, `green`, et `blue` doivent être des structures `picture` correctement initialisées avec des champs valides.
- Les images `red`, `green`, et `blue` doivent avoir la même taille (largeur et hauteur) pour être combinées.

@assigns 
- alloue de la mémoire pour une nouvelle image `p` en couleur (3 canaux).

@ensure 
- Si les conditions sont respectées (les images sont en niveaux de gris et de taille identique), renvoie une image composée de ces trois images en niveaux de gris, chacune représentant une composante de couleur (rouge, vert, bleu).
- Si les conditions ne sont pas respectées, renvoie une image vide (avec des dimensions nulles et `NULL` pour les pixels).
*/ 
picture merge_picture(picture red, picture green, picture blue){
    picture p;
    int gray_condition=(is_gray_picture(red) && is_gray_picture(green) && is_gray_picture(blue));
    int size_condition=(red.h==green.h && green.h==blue.h && red.l==green.l && green.l==blue.l);
   
    if(gray_condition && size_condition){
        p=create_picture(red.l,red.h,3);
        
        for(int i=0;i<p.h;i++){ //on remplie les pixels
            for(int j=0;j<p.l;j++){              
                modifierbyte(&p,i,j,RED,lecturebyte(red,i,j,GRAY)); 
                modifierbyte(&p,i,j,GREEN,lecturebyte(green,i,j,GRAY));
                modifierbyte(&p,i,j,BLUE,lecturebyte(blue,i,j,GRAY));
            }    
        }             
    }
    
    else {p.h=0;p.l=0;p.nbc=0;p.image=NULL;}
    return p;

}


/////////////////  Manipulation directe des valeurs des pixels


/*
@require 
- p existe.
- factor est supérieur à 0.

@assigns 
- Alloue de la mémoire pour une nouvelle image `p2` qui est une copie de l'image d'entrée `p`.

@ensure  
- Si les conditions sont respectées, renvoie une nouvelle image dont les pixels ont été éclaircis par le facteur `factor`.
- Si le facteur est inférieur à 0 ou si l'image est vide, un message d'erreur est affiché et le programme se termine.

*/ 
byte max_255(int a){if(a<256) return (byte)a; return 255;} //fonction qui servira en cas de dépassement 

picture brighten_picture(picture p, double factor){
    if(is_empty_picture(p)){fprintf(stderr,"Erreur dans brighten_picture() :image nulle, on ne peut la convertir\n");exit(2);}
    if (factor<0){
        fprintf(stderr,"Erreur dans brighten_picture() :Facteur de luminosité invalide (doit être >= 0)\n");
        exit(2);
    }
    picture p2=copy_picture(p);
    int v;
    for(int i=0;i<p2.h*p2.l*p2.nbc;i++){
        v = factor* p2.image[i];
        
        p2.image[i]= max_255(v);  
    }
    return p2;
}

/*
@require 
- p existe.
- number est supérieur à 0.

@assigns 
- Alloue une nouvelle image `p2` qui est une copie de l'image d'entrée `p`.

@ensure 
- Si l'image est valide et le nombre d'itérations est supérieur ou égal à 0, renvoie une nouvelle image où certains pixels ont été "fondus" avec leurs voisins selon une logique de luminance (pour les images en couleur ou en niveaux de gris).
- Si l'image est vide ou si `number` est inférieur à 0, un message d'erreur est affiché et le programme se termine.

 */
picture melt_picture(picture p, int number){

    if(is_empty_picture(p)){fprintf(stderr,"Erreur dans melt_picture() :image nulle, on ne peut la convertir\n");exit(2);}
    if (number<0){
        fprintf(stderr,"Erreur dans melt_picture() :number invalide (doit être >= 0)\n");
        exit(2);
    }

    picture p2=copy_picture(p);
    
    for (int k=0; k<number; k++) {
        int i = rand()*(float )p2.h/RAND_MAX;
        int j = rand()*(float )p2.l/RAND_MAX;
        if (i < p2.h - 1){ 

            if(is_gray_picture(p2)){ //image pas en couleurs
                if ( lecturebyte(p2,i,j,GRAY) < lecturebyte(p2,i+1,j,GRAY)){ 
                    modifierbyte(&p2,i+1,j,GRAY,lecturebyte(p2,i,j,GRAY));
                }
            }  
            
            else if(is_color_picture(p2)){ // cas où image de couleurs
                //on cherche le pixel le plus sombre 
                byte value_gray_pixel_haut=0.299*lecturebyte(p,i,j,RED)+ 0.587*lecturebyte(p,i,j,GREEN)+ 0.114*lecturebyte(p,i,j,BLUE);
                byte value_gray_pixel_bas=0.299*lecturebyte(p,i+1,j,RED)+ 0.587*lecturebyte(p,i+1,j,GREEN)+ 0.114*lecturebyte(p,i+1,j,BLUE);

                if ( value_gray_pixel_haut < value_gray_pixel_bas){
                    //on modifie les 3 composantes
                    modifierbyte(&p2,i+1,j,RED,lecturebyte(p2,i,j,RED));
                    modifierbyte(&p2,i+1,j,GREEN,lecturebyte(p2,i,j,GREEN));
                    modifierbyte(&p2,i+1,j,BLUE,lecturebyte(p2,i,j,BLUE));
                }
                    
            }  
        }
    }    
    return p2;
}

/////////////////  Utilisation de LUT

/*
@require 
- p existe.

@assigns
-alloue la mémoire pour l'image inversée.

@ensure  
- Si l'image est valide, renvoie une nouvelle image avec les couleurs ou niveaux de gris inversés (en utilisant la LUT).
- Si l'image est vide, un message d'erreur est affiché et le programme se termine.

 */
picture inverse_picture(picture p){
    if(is_empty_picture(p)){fprintf(stderr,"Erreur dans inverse_picture() :image nulle, on ne pas l'inverser\n");exit(2);}
    
    
    lut l=create_lut(256);
    for(int i=0;i<l.n;i++) l.values[i]=255-i; //on remplie la LUT
    picture p2=appli_lut(p,l);

    clean_lut(&l); //on oublie pas de libérer la mémoire utilisée
    return p2;
}

/*
@require
- p existe.
- p non vide.

@assigns
-alloue la mémoire pour le tableau de taille 2 contenant lez min et le max des bytes.

@ensure  
- Renvoie un tableau de 2 éléments contenant la valeur minimale et la valeur maximale des pixels de l'image.
- Si l'image est vide, un message d'erreur est affiché et le programme se termine.

 */


byte *min_max(picture p){
    if(is_empty_picture(p)){fprintf(stderr,"Erreur dans min_max():image nulle\n");exit(2);}
    byte *tab=malloc(2*sizeof(byte)); 
    
    byte min=p.image[0],max=min; //on initialise min et max à la valeur du premier pixel
    byte value; 
    for(int i=1;i<p.l*p.h;i++){ //recherche du min et max en meme temps
        value=p.image[i];
        if(value > max) max=value;
        if(value < min) min=value;
    } 
    tab[0]=min;tab[1]=max;
    return tab; 
}


/*
@require 
- p existe.

@assigns 
- Alloue la mémoire pour l'image résultante p2.


@ensure 
- Renvoie une nouvelle image avec des valeurs de pixels normalisées dynamiquement en fonction des valeurs min et max de l'image initiale.
- Si l'image est vide, un message d'erreur est affiché et le programme se termine.
- La mémoire allouée pour la LUT, le tableau contenant les valeurs min et max, et l'image `p2` est libérée à la fin de la fonction.

 */
picture normalize_dynamic_picture(picture p){
    if(is_empty_picture(p) ){fprintf(stderr,"Erreur dans normalize_dynamic_picture() :on ne pas la normaliser (image nulle) \n");exit(2);}
    
    byte *tab=min_max(p);
    byte min=tab[0],max=tab[1];
    free(tab); //on ouble pas de libérer la mémoire du tableau contenant le min et le max
    int n=max-min;
    lut l=create_lut(n);
    for(int i=0;i<l.n;i++) l.values[i]=i*255/n;//on remplie la LUT remarque 255/n est la pente qui permet que le byte de valeur min soit à 0 et le max à 255

    picture p2=appli_lut(p,l);

    clean_lut(&l); //on oublie pas de libérer la mémoire utilisée
    return p2;
}


/*
@require 
- p existe.
- nb_levels supérieur à 2.

@assigns 
- Alloue de la mémoire pour une nouvelle image p2

@ensure  
- Renvoie une nouvelle image avec les niveaux selon `nb_levels`. 
- Si l'image est vide ou si `nb_levels` est inférieur à 2, un message d'erreur est affiché et le programme se termine.

 */
picture set_levels_picture(picture p, byte nb_levels){
    if(is_empty_picture(p) ){fprintf(stderr,"Erreur dans set_levels_picture(): image est nulle \n");exit(2);}
    if( nb_levels < 2){fprintf(stderr,"Erreur dans set_levels_picture(): on exige nb_levels > 1  \n");exit(2);}
    
    lut l=create_lut(nb_levels);
    byte value_pallier=255/(nb_levels-1); //valeur d'un palier entre deux différent niveaux
    

    for(int i=0;i<(nb_levels-1);i++) l.values[i]=i*value_pallier;//on remplie les nb_levels-1 premiereres valeurs de la LUT
    l.values[nb_levels-1]=255; //on met 255 comme derniere valeur de la LUT 
    picture p2=appli_lut(p,l);

    clean_lut(&l); //on oublie pas de libérer la mémoire utilisée
    return p2;


}

/*
@require 
- p existe. 
- facteur supérieur à 0.

@assigns 
- Alloue de la mémoire pour une nouvelle image p2.

@ensure  
- Renvoie une nouvelle image avec la luminosité ajustée en fonction du facteur spécifié, où chaque pixel est transformé à l'aide de la LUT.
- Si l'image est vide ou si `factor` est inférieur ou égal à 0, un message d'erreur est affiché et le programme se termine.

 */
picture brighten_picture_lut(picture p, double factor){
    if(is_empty_picture(p) ){fprintf(stderr,"Erreur dans brighten_picture_lut(): image nulle \n");exit(2);}
    if( factor < 0){fprintf(stderr,"Erreur dans brighten_picture_lut(): on exige factor >0  \n");exit(2);}
    
    lut l=create_lut(256);
    

    for(int i=0;i<256;i++) l.values[i]=max_255(i*factor);//on remplie les nb_levels-1 premiereres valeurs de la LUT
    
    picture p2=appli_lut(p,l);

    clean_lut(&l); //on oublie pas de libérer la mémoire utilisée
    return p2;
}

/////////////////  Opération arithmétiques sur les images

/*
@require 
- p1 et p2 non nulles et sont de même taille et de même type.

@assigns 
- Alloue de la mémoire pour une nouvelle image p3.

@ensure  
- Renvoie une nouvelle image qui contient la différence pixel par pixel entre `p1` et `p2`. 
- Si l'une des images est nulle ou si leurs tailles diffèrent, le programme affiche un message d'erreur et se termine.

 */
picture difference(picture p1,picture p2){
    if(is_empty_picture(p1)){fprintf(stderr,"Erreur dans difference() :La première image est nulle, on ne peut pas faire la différence \n");exit(2);}
    if(is_empty_picture(p2)){fprintf(stderr,"Erreur dans difference() :La deuxième image est nulle, on ne peut pas faire la différence \n");exit(2);}
    
    if(p1.h!=p2.h || p1.l!=p2.l){fprintf(stderr,"Erreur dans difference() :images de tailles différentes \n");exit(2);}

    picture p3=create_picture(p1.l,p1.h,p1.nbc);
    for(int i=0;i<p1.l*p1.h*p1.nbc;i++) p3.image[i]= p1.image[i]-p2.image[i]; //on remplie les pixels

    return p3;
}

/*
@require 
- p1 et p2 non nulles, de même taille et de même type.

@assigns 
- Alloue de la mémoire pour une nouvelle image p3.

@ensure 
- Renvoie une nouvelle image (`p3`) où chaque pixel est égal à la valeur la plus sombre entre les pixels correspondants de `p1` et `p2`.
- Si les images sont invalides ou de tailles différentes, le programme affiche un message d'erreur et termine l'exécution.

 */
picture mult_picture(picture p1,picture p2){
    if(is_empty_picture(p1)){printf("Erreur dans mult_picture() :La première image est nulle, on ne peut pas faire la différence \n");exit(2);}
    if(is_empty_picture(p2)){printf("Erreur dans mult_picture() :La deuxième image est nulle, on ne peut pas faire la différence \n");exit(2);}
    
    
    if(p1.l!=p2.l || p1.h!=p2.h || p1.nbc!=p2.nbc){printf("Erreur dans mult_picture() :on exige largeur(p1)=hauteur(p2) \n");exit(2);}
    picture p3=create_picture(p1.l,p1.h,p1.nbc);
    

    for (int i=0; i< p1.l*p1.h*p1.nbc; i++) { //il suffit de prendre le pixel le plus sombre
        if(p1.image[i]<p2.image[i]) p3.image[i] = p1.image[i];
        else p3.image[i] = p2.image[i];
    }
    return p3;
}


/*
@require 
- les images p1,p2 et p3 sont non nulles; de même taille.

@assigns
- Alloue la mémoire pour l'image contenant la mixture p.

@ensure 
- Renvoie une nouvelle image `p` où chaque pixel est une combinaison des pixels correspondants de `p1` et `p2` en fonction des valeurs de `p3`.
- Si les images sont invalides ou de tailles différentes, le programme affiche un message d'erreur et termine l'exécution.

 */

picture mix_picture(picture p1, picture p2, picture p3){
    if(is_empty_picture(p1)){fprintf(stderr,"Erreur dans mix_picture() :La première image est nulle, on ne peut pas faire la différence \n");exit(2);}
    if(is_empty_picture(p2)){fprintf(stderr,"Erreur dans mix_picture() :La deuxième image est nulle, on ne peut pas faire la différence \n");exit(2);}
    if(is_empty_picture(p3)){fprintf(stderr,"Erreur dans mix_picture() :La troisième image est nulle, on ne peut pas faire la différence \n");exit(2);}
    
    int size_condition=(p1.h==p2.h && p2.h==p3.h && p1.l==p2.l && p2.l==p3.l);

    if(size_condition==0){fprintf(stderr,"Erreur dans mix_picture() :les images ne sont pas de la même taille \n");exit(2);}
    //on va créer l'image p avec des copies (ou convertion des 3 autres matrices)
    picture p1_bis,p2_bis,p3_bis,p=create_picture(p1.l,p1.h,3);
    //si les images ne sont pas du même type (couleur ou non) on convertit les autres 
    
    if(is_gray_picture(p1)) p1_bis=convert_to_color_picture(p1);
    else p1_bis=copy_picture(p1);

    if(is_gray_picture(p2)) p2_bis=convert_to_color_picture(p2);
    else p2_bis=copy_picture(p2);

    if(is_gray_picture(p3)) p3_bis=convert_to_color_picture(p3);
    else p3_bis=copy_picture(p3);

    double alpha_r,alpha_g,alpha_b;
    int red,green,blue;  //on met double au cas ou il y a dépassement
    for(int i=0;i<p1.h;i++){ //on remplie les pixels
        for(int j=0;j<p1.l;j++){ 
            alpha_r= lecturebyte(p3_bis,i,j,RED)/255 ; alpha_g= lecturebyte(p3_bis,i,j,GREEN)/255 ; alpha_b= lecturebyte(p3_bis,i,j,BLUE)/255;             
            
            red= (1-alpha_r)*lecturebyte(p1_bis,i,j,RED) + alpha_r*lecturebyte(p2_bis,i,j,RED); //les valeurs de result(i,j,c)
            green= (1-alpha_g)*lecturebyte(p1_bis,i,j,GREEN) + alpha_g*lecturebyte(p2_bis,i,j,GREEN);
            blue= (1-alpha_b)*lecturebyte(p1_bis,i,j,BLUE) + alpha_b*lecturebyte(p2_bis,i,j,BLUE);
            
            modifierbyte(&p,i,j,RED, max_255(red)); 
            modifierbyte(&p,i,j,GREEN, max_255(green));
            modifierbyte(&p,i,j,BLUE, max_255(blue));
        }    
    }  

    clean_picture(&p1_bis); //on libère les images temporaires
    clean_picture(&p2_bis);
    clean_picture(&p3_bis);

    return p;
}

/////////////////  Re-échantillonnage d’images

/*
@require 
- l'image entrée est non nulle.
- les dimensions entrée sont supérieures strictement à 1.

@assigns 
- Alloue la mémoire pour une nouvelle image.

@ensure  
- Renvoie l'image `new_image` qui est une version redimensionnée de l'image source, réalisée par la méthode du voisin le plus proche.
- Si l'image source est vide ou si `width` ou `height` sont invalides, une erreur est affichée et le programme se termine.

 */

picture resample_picture_nearest(picture image, unsigned int width, unsigned int height){
    if(is_empty_picture(image)){fprintf(stderr,"Erreur dans resample_picture_nearest() :image nulle \n");exit(2);}
    if( width <1 || height<1 ){fprintf(stderr,"Erreur dans resample_picture_nearest(): on exige width >1 et height >1\n");exit(2);}
    
    picture  new_image=create_picture(width,height,image.nbc);

    double j_scale= ((double)image.l)/width , i_scale=((double)image.h)/height; //on utilise la convertion pour évité que le résultat soit un entier à cause des types de image.l et image.h
    int src_j,src_i;
    for(int i=0;i<(int)height;i++){ //on remplie les pixels
        for(int j=0;j<(int)width;j++){ 
            src_j = j * j_scale;
            src_i = i * i_scale;

            if(is_gray_picture(image)){ //cas image en niveau de gris
                modifierbyte(&new_image,i,j,GRAY,lecturebyte(image,src_i,src_j,GRAY));
            }
            else if(is_color_picture(image)){ // cas image en couleurs: on change les trois composantes
                modifierbyte(&new_image,i,j,RED,lecturebyte(image,src_i,src_j,RED));
                modifierbyte(&new_image,i,j,GREEN,lecturebyte(image,src_i,src_j,GREEN));
                modifierbyte(&new_image,i,j,BLUE,lecturebyte(image,src_i,src_j,BLUE));
            }
        }    
    } 
    return new_image;
}


/*
@require 
- l'image entrée est non nulle.
- les dimensions entrée sont supérieures strictement à 1.

@assigns 
- Alloue la mémoire pour une nouvelle image.

@ensure  
- Renvoie l'image `new_image` qui est une version redimensionnée de l'image source, réalisée par interpolation bilinéaire.
- Si l'image source est vide ou si `width` ou `height` sont invalides, une erreur est affichée et le programme se termine.

 */
int min(int a,int b){if(a<b) return a; return b;}

picture resample_picture_bilinear(picture image, unsigned int width, unsigned int height){
    if(is_empty_picture(image)){fprintf(stderr,"Erreur dans resample_ picture_bilinear() :image nulle \n");exit(2);}
    if( width <1 || height<1 ){fprintf(stderr,"Erreur dans resample_picture_bilinear(): on exige width >1 et height >1\n");exit(2);}
    
    picture  new_image=create_picture(width,height,image.nbc);

    double j_scale= ((double)image.l)/width , i_scale=((double)image.h)/height; //on utilise la convertion pour évité que le résultat soit un entier à cause des types de image.l et image.h
    int j1,i1,j2,i2;
    double src_i,src_j;
    for(int i=0;i<(int)height;i++){ //on remplie les pixels
        for(int j=0;j<(int)width;j++){
            src_i = i * i_scale;
            src_j = j * j_scale;

            j1 = (int)src_j;
            i1 = (int)src_i;

            j2 = min(j1 + 1,(int) (image.l - 1)); //on convertit le type pour éviter le warning
            i2 = min(i1 + 1,(int) (image.h - 1));

            double alpha =  src_j - j1;
            double beta = src_i - i1;

           
            for(int k=0;k<image.nbc;k++){
                
                int value=(1 - alpha) * (1 - beta) * lecturebyte(image,i1,j1,k) + alpha * (1 - beta) * lecturebyte(image,i1,j2,k) + (1 - alpha) * beta * lecturebyte(image,i2,j1,k) + alpha * beta * lecturebyte(image,i2,j2,k);
                modifierbyte(&new_image,i,j,k,max_255(value)); //on fait attention au dépassement
                
            }
            
        }    
    } 
    return new_image;
}


/////////////////  faciliter la creation de l'image

void create_image(char **argv,picture p,char *ajout_nom,enum image_type type){ //fonction qui crée l'image
    
    char *extension;
    if(p.nbc==1) extension="pgm";
    else extension="ppm";

    char *name=name_from_path(argv[type]);
    char *new_name=concat_parts("images",name,ajout_nom,extension);
    write_picture(p,new_name);

    //on oublie pas de libérer la mémoire utilisée
    clean_picture(&p); 
    free(new_name);
    free(name);
}