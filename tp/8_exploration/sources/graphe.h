#ifndef GRAPHE_H
#define GRAPHE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdarg.h>
#include <time.h>
#include <math.h>

typedef struct voisins {
  int* sommets;
  int n;
} voisins; // Tableau de sommets

typedef struct graphe {
  voisins* adj; // adj[i] = tableau des voisins du sommet i
  int n; // Nombre de sommets du graphe
} graphe;


voisins new_voisins(int n, ...);

graphe new_graphe(int n, ...);

void liberer(graphe g);

void ajouter_arc(graphe g, int s, int t);

typedef int* solution;

typedef struct solution_partielle {
  int* couleurs;
  int rang; // Indice du prochain sommet à colorier
} solution_partielle;


int* copie(int* tab, int n);

solution_partielle racine(graphe g);

solution naive(graphe g);

int plus_grande_couleur(int* couleurs, int n);

solution coloration_bb(graphe g, solution_partielle p, solution opti);

solution coloration(graphe g);

void to_neato(char* filename, graphe g, solution coloration);

#endif