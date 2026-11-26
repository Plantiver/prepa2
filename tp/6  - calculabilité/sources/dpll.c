#include "sat.h"

bool est_sat(char *fichier_fnc) {
    return false; // TODO
}

int main(int argc, char** argv) {
    fnc f1 = new_fnc(3, new_clause(2, 1, 2),
                        new_clause(2, -1, 4),
                        new_clause(1, 4));
                        
    fnc f2 = new_fnc(3, new_clause(2, 1, 2),
                        new_clause(2, -1, 4),
                        new_clause(1, 4));

    fnc f3 = new_fnc(4, new_clause(2, 1, 2),
                        new_clause(2, -2, 4),
                        new_clause(2, -4, 1),
                        new_clause(1, -1));

    afficher(f1);
    afficher(f2);
    afficher(f3);
    printf("Test_est_unitaire: %d\n",est_unitaire(new_clause(2, 1, 2))==0);
    printf("Test_trouver_unitaire: %d\n",trouver_unitaire(f1)==2);

	/* Removed to not modify satisfiability ouput
	propagation_fnc(&f1,4);
	afficher(f1);
	*/
	printf("Test_dpll1 %d\n",dpll(f1)==1);
	printf("Test_dpll2 %d\n",dpll(f2)==1);
	printf("Test_dpll3 %d\n",dpll(f3)==0);

	printf("\n");
    // Exercice 4 - Test du fichier
    char *nom_fichier = "ex_triplage_equipes.txt";
    bool satisfiable = est_sat(nom_fichier);
    printf("Résultat pour %s: %s",
                nom_fichier,
                satisfiable ? "Satisfiable" : "Non-satisfiable");
    printf("\nFin du programme\n");
    return 0;
}
