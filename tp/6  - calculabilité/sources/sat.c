#include "sat.h"

#define ABS(x) (((x)>0) ? (x) : -(x))

clause new_clause(int n, ...) {
    va_list valist;
    clause c;
    c.taille = n;
    c.litteraux = malloc(n * sizeof(int));

    va_start(valist, n);

    for (int i = 0; i < n; i++) {
        c.litteraux[i] = va_arg(valist, int);
    }

    va_end(valist);

    return c;
}

fnc new_fnc(int n, ...) {
    va_list valist;
    fnc f;
    f.taille = n;
    f.clauses = malloc(n * sizeof(clause));

    va_start(valist, n);

    for (int i = 0; i < n; i++) {
        f.clauses[i] = va_arg(valist, clause);
    }

    va_end(valist);

    return f;
}

fnc *copie_fnc(fnc f) {
	fnc*r=malloc(sizeof(fnc));
	r->taille = f.taille;
	r->clauses = malloc(f.taille*sizeof(clause));
	for (int i=0;i<f.taille;i++) {
		r->clauses[i].taille = f.clauses[i].taille;
		r->clauses[i].litteraux = malloc(f.clauses[i].taille*sizeof(int));
		memcpy(r->clauses[i].litteraux,f.clauses[i].litteraux,f.clauses[i].taille*sizeof(int));
	}
	return r;
}

void free_fnc_interne(fnc*f) {
	for (int i=0;i<f->taille;i++) {
	    free(f->clauses[i].litteraux);
	}
	free(f->clauses);
}

void free_fnc(fnc *f) {
    free_fnc_interne(f);
    free(f);
}

void afficher_litteraux(int i) {
	if (i>=0) printf("x%d",i);
	else printf("!x%d",-i);
}

void afficher_clause(clause c) {
	if (c.taille==0) return;
	afficher_litteraux(c.litteraux[0]);
    for (int i=1;i<c.taille;i++) {
    	printf("∨");
    	afficher_litteraux(c.litteraux[i]);
    }
}

void afficher(fnc f) {
    if (f.taille==0) return;
    printf("(");
    afficher_clause(f.clauses[0]);
    printf(")");
    for (int i=1;i<f.taille;i++) {
    	printf("∧(");
		afficher_clause(f.clauses[i]);
    	printf(")");
    }
    printf("\n");
}

bool est_unitaire(clause cls) {
	return cls.taille==1;
}

int trouver_unitaire(fnc formule) {
	for (int i=0;i<formule.taille;i++) {
		if (est_unitaire(formule.clauses[i])) return i;
	}
    return -1;
}

void propagation_clause(clause *cls, int i) {
    for (int j=0;j<cls->taille;j++) {
    	if (cls->litteraux[j]==-i) {
    		cls->litteraux[j--]=cls->litteraux[--cls->taille];
    	}
    }
}

bool satisfaite_par_propagation(clause cls, int i) {
    for (int j=0;j<cls.taille;j++) {
    	if (cls.litteraux[j]==i) return true;
    }
    return false;
}

void propagation_fnc(fnc *formule, int i) {
    for (int j=0;j<formule->taille;j++) {
    	if (satisfaite_par_propagation(formule->clauses[j],i)) {
    		free(formule->clauses[j].litteraux);
    		formule->clauses[j--]=formule->clauses[--formule->taille];
    	} else {
    		propagation_clause(formule->clauses+j,i);
    	}
    }
}

bool contient_vide(fnc formule) {
    for (int i=0;i<formule.taille;i++) {
    	if (formule.clauses[i].taille==0) return true;
    }
    return false;
}

int un_litteral(fnc formule) {
	for (int i=0;i<formule.taille;i++) {
		if (formule.clauses[i].taille>0) return ABS(formule.clauses[i].litteraux[0]);
	}
    return 0;
}

bool dpll(fnc formule) {
	if (formule.taille==0) return true;
	if (contient_vide(formule)) return false;
	int l = un_litteral(formule);
	fnc*f1 = copie_fnc(formule);
	fnc*f2 = copie_fnc(formule);

	propagation_fnc(f1,l);
	propagation_fnc(f2,l);
	
	bool r = dpll(*f1) || dpll(*f2);
	
	free_fnc(f1);
	free_fnc(f2);
    return r;
}
