#include "graphe.h"
#include <string.h>

void creer_pdf(graphe g, solution colo, char* nom) {
  int file_length = strlen(nom) + 5;

  char* dot_file = malloc(file_length * sizeof(char));
  dot_file = strcpy(dot_file, nom);
  dot_file = strcat(dot_file, ".dot");
  to_neato(dot_file, g, colo);

  int cmd_size = strlen("circo -Tpdf  > ") + 2*file_length;
  char *cmd = malloc(cmd_size * sizeof(char));
  sprintf(cmd, "circo -Tpdf %s.dot > %s.pdf", nom, nom);
  system(cmd);

  free(dot_file);
  free(cmd);
}

graphe ex_trivial() {
  voisins v0 = new_voisins(2, 1, 2);
  voisins v1 = new_voisins(2, 0, 2);
  voisins v2 = new_voisins(2, 0, 1);

  graphe g = new_graphe(3, v0, v1, v2);
  return g;
}

void test_ex_trivial() {
  graphe g = ex_trivial();
  solution colo = coloration(g);
  creer_pdf(g, colo, "trivial");
  liberer(g);
  free(colo);
}

graphe ex_aleatoire(int nb_sommets) {
  graphe g;
  g.n = nb_sommets;
  g.adj = malloc(nb_sommets * sizeof(voisins));
  for (int i = 0; i < nb_sommets; i++) {
    g.adj[i].sommets = NULL;
    g.adj[i].n = 0;
  }

  for (int i = 0; i < nb_sommets; i++) {
    for (int j = 0; j < i; j++) {
      if (rand() % 2 == 0) { // Une chance sur trois
        ajouter_arc(g, i, j);
      }
    }
  }
  return g;
}

void test_ex_aleatoire() {
  graphe g = ex_aleatoire(20);
  solution colo = coloration(g);
  creer_pdf(g, colo, "aleatoire");
  liberer(g);
  free(colo);
}



int main(int argc, char* argv[]) {
  srand(time(NULL));

  test_ex_trivial();
  test_ex_aleatoire();

  return 0;
}