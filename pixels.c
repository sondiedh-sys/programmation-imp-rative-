#include <stdlib.h>
#include "pixels.h"

/*
@require 
- l'image p existe.

@assigns

@ensure 
- renvoie la valeur du pixel dont on entre les coordonnées.
*/


byte lecturebyte(picture p,int i,int j,enum c_couleur couleur){ 
    return p.image[((i* p.l + j)* p.nbc) + couleur]; 
} 


/*
@require 
- l'image p existe.

@assigns 
- modifie le pixel choisi.

@ensure 
- Donne la valeur value au pixe"l dont on donne les coordonnées.
*/

void modifierbyte(picture *p,int i,int j,enum c_couleur couleur,byte value){ 
    p->image[((i * p->l + j) * p->nbc) + couleur]=value; 
} 

