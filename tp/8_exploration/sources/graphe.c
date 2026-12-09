#include "graphe.h"

voisins new_voisins(int n, ...) {
    va_list valist;
    voisins vs;
    vs.n = n;
    vs.sommets = malloc(n * sizeof(int));

    va_start(valist, n);

    for (int i = 0; i < n; i++) {
        vs.sommets[i] = va_arg(valist, int);
    }

    va_end(valist);

    return vs;
}

graphe new_graphe(int n, ...) {
    va_list valist;
    graphe g;
    g.n = n;
    g.adj = malloc(n * sizeof(voisins));

    va_start(valist, n);

    for (int i = 0; i < n; i++) {
        g.adj[i] = va_arg(valist, voisins);
    }

    va_end(valist);

    return g;
}

void liberer(graphe g) {
  for (int i = 0; i < g.n; i++) {
    free(g.adj[i].sommets);
  }
  free(g.adj);
}

void ajouter_arc(graphe g, int s, int t) {
  g.adj[s].n += 1;
  if (g.adj[s].n == 1) {
    g.adj[s].sommets = malloc(sizeof(int));  
  }
  else {
    g.adj[s].sommets = realloc(g.adj[s].sommets, g.adj[s].n * sizeof(int));
  }
  g.adj[s].sommets[g.adj[s].n - 1] = t;

  g.adj[t].n += 1;
  if (g.adj[t].n == 1) {
    g.adj[t].sommets = malloc(sizeof(int));  
  }
  else {
    g.adj[t].sommets = realloc(g.adj[t].sommets, g.adj[t].n * sizeof(int));
  }
  g.adj[t].sommets[g.adj[t].n - 1] = s;
}

int* copie(int* tab, int n) {
  return NULL; //‌TODO
}

solution_partielle racine(graphe g) {
  // TODO
}

solution naive(graphe g) {
  // TODO
}

int plus_grande_couleur(int* couleurs, int n) {
  return -1; // TODO
}

solution coloration_bb(graphe g, solution_partielle p, solution opti) {
  return opti; // TODO
}

solution coloration(graphe g) {
  return NULL; // TODO
}

void to_neato(char* filename, graphe g, solution coloration) {
  FILE *f = fopen(filename, "w");
  int m = plus_grande_couleur(coloration, g.n);
  fprintf(f, "graph G {\n\tnode [shape = point width=0.4]\n");
  for (unsigned int i = 0; i < g.n; i++) {
    int nc = coloration[i];
    float c = (float) nc/ (m + 1);
    fprintf(f, "\t%d[color=\"%2f,%f,%f\" label=\"%d\"];\n", i, c, (nc % 2 == 0) ? 0.95 : 0.7, (nc  % 2 == 0) ? 0.95 : 0.8, nc);
    for (unsigned int j = 0; j < g.adj[i].n; j++) {
      if (i < g.adj[i].sommets[j]) {
        fprintf(f, "\t%d -- %d;\n", i, g.adj[i].sommets[j]);
      }
    }
  }
  fprintf(f, "}\n");
  fclose(f);
}