# PRIM : Outil de Traitement d'Images en C

Ce projet implémente divers algorithmes de traitement d'images bas niveau en langage **C**. Il permet de manipuler les pixels d'images aux formats PGM (niveaux de gris) et PPM (couleurs).

## Opérations Implémentées

- **Conversions** : Passage de niveaux de gris à couleurs et inversement, extraction de canaux RGB.
- **Manipulation de Contraste et Luminosité** : 
  - Application de coefficients de luminosité, avec optimisation via tables de correspondance (Look-Up Table / LUT).
  - Étirement et normalisation de la dynamique de l'image.
  - Réduction ou quantification du nombre de niveaux de gris.
- **Opérations Géométriques (Redimensionnement)** :
  - Échantillonnage "Au plus proche" (Nearest Neighbor).
  - Interpolation Bilinéaire (Bilinear interpolation) pour des redimensionnements plus lisses.
- **Fusion et Filtrage** :
  - Produit basique entre deux images (ex: application d'un masque).
  - Algorithmes de "fonte" (melt) et de mélange conditionnel (mix_picture).
  - Calcul de différence entre deux images.

## Architecture & Compilation

Le projet repose sur la gestion rigoureuse de la mémoire (tableaux 1D/2D alloués dynamiquement) et la logique impérative brute de bas niveau.

```bash
make
./main <image_pgm_entree> <image_ppm_entree>
```
