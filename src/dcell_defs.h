#ifndef DCELL_DEFS_H
#define DCELL_DEFS_H

/**
 * Tuples are represented the same way like in the paper
 * The k most element is represented in the lowest index
 * [a_k, a_k-1, ..., a_0]
*/

struct DCellParams {
  int n;      // Number of servers in DCell0
  int max_k;  // Maximum DCell level
  int *t;     // Number of servers
  int *g;     // Number of sub-DCells, g_0 is not included, it starts in g_1
};

struct DCellRegistry {
  struct DCellParams params;
};

#endif