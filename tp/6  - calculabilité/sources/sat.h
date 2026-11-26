#ifndef SAT_H
#define SAT_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>

typedef struct clause {
	int*litteraux;
	int taille;
} clause;

typedef struct fnc {
	clause*clauses;
	int taille;
} fnc;


fnc *copie_fnc(fnc f);

void free_fnc(fnc *f);

void afficher_clause(clause c);

void afficher(fnc f);

clause new_clause(int n, ...);

fnc new_fnc(int n, ...);

bool est_unitaire(clause cls);

int trouver_unitaire(fnc formule);

void propagation_clause(clause *cls, int i);

bool satisfaite_par_propagation(clause cls, int i);

void propagation_fnc(fnc *formule, int i);

bool contient_vide(fnc formule);

int un_litteral(fnc formule);

bool dpll(fnc formule);

#endif // SAT_H
