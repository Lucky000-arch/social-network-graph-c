/* Social Network Analysis | Adjacency-List Graph | BFS Suggestions + DFS
 * Connectivity */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 50
#define DATA_FILE "network.dat"
typedef struct Node {
  int id;
  struct Node *next;
} Node;
typedef struct {
  int id;
  char name[50];
  Node *adj;
} User;
typedef struct {
  int id;
  char name[50];
  int mc;
} Sug;
User U[MAX];
int N = 0, vis[MAX];
int idx(int id) {
  for (int i = 0; i < N; i++)
    if (U[i].id == id)
      return i;
  return -1;
}
Node *mkNode(int id) {
  Node *n = malloc(sizeof(Node));
  n->id = id;
  n->next = NULL;
  return n;
}
int isFr(int a, int b) {
  int i = idx(a);
  for (Node *c = i < 0 ? NULL : U[i].adj; c; c = c->next)
    if (c->id == b)
      return 1;
  return 0;
}
void line(const char *s, int n) {
  for (int i = 0; i < n; i++)
    printf("%s", s);
  printf("\n");
}
void addUser(int id, const char *nm) {
  if (idx(id) != -1) {
    printf("  [!] ID %d exists.\n", id);
    return;
  }
  if (N >= MAX) {
    printf("  [!] Network full.\n");
    return;
  }
  U[N].id = id;
  U[N].adj = NULL;
  strncpy(U[N].name, nm, 49);
  N++;
  printf("  [+] '%s' (ID:%d) added to network.\n", nm, id);
}
void addFriend(int a, int b) {
  if (a == b) {
    printf("  [!] Cannot befriend yourself.\n");
    return;
  }
  if (isFr(a, b)) {
    printf("  [!] Already friends.\n");
    return;
  }
  int i = idx(a), j = idx(b);
  if (i < 0 || j < 0) {
    printf("  [!] User not found.\n");
    return;
  }
  Node *n1 = mkNode(b);
  n1->next = U[i].adj;
  U[i].adj = n1;
  Node *n2 = mkNode(a);
  n2->next = U[j].adj;
  U[j].adj = n2;
  printf("  [+] %s <-> %s are now friends.\n", U[i].name, U[j].name);
}
void rmLink(Node **h, int id) {
  Node *p = NULL, *c = *h;
  while (c && c->id != id) {
    p = c;
    c = c->next;
  }
  if (c) {
    if (p)
      p->next = c->next;
    else
      *h = c->next;
    free(c);
  }
}
void delFriend(int a, int b) {
  int i = idx(a), j = idx(b);
  if (i < 0 || j < 0) {
    printf("  [!] User not found.\n");
    return;
  }
  if (!isFr(a, b)) {
    printf("  [!] Not friends.\n");
    return;
  }
  rmLink(&U[i].adj, b);
  rmLink(&U[j].adj, a);
  printf("  [+] Friendship between %s and %s deleted.\n", U[i].name, U[j].name);
}
void suggest(int uid) {
  int i = idx(uid);
  if (i < 0) {
    printf("  [!] User not found.\n");
    return;
  }
  Sug sg[MAX];
  int sc = 0;
  for (Node *f = U[i].adj; f; f = f->next) {
    int fi = idx(f->id);
    if (fi < 0)
      continue;
    for (Node *ff = U[fi].adj; ff; ff = ff->next) {
      int c = ff->id;
      if (c == uid || isFr(uid, c))
        continue;
      int fnd = 0;
      for (int k = 0; k < sc; k++)
        if (sg[k].id == c) {
          sg[k].mc++;
          fnd = 1;
          break;
        }
      if (!fnd) {
        int ci = idx(c);
        sg[sc].id = c;
        sg[sc].mc = 1;
        strncpy(sg[sc].name, ci >= 0 ? U[ci].name : "?", 49);
        sc++;
      }
    }
  }
  for (int a = 0; a < sc - 1; a++)
    for (int b = 0; b < sc - a - 1; b++)
      if (sg[b].mc < sg[b + 1].mc) {
        Sug t = sg[b];
        sg[b] = sg[b + 1];
        sg[b + 1] = t;
      }
  line("-", 52);
  printf("  Suggestions for %s (BFS Level-2)\n", U[i].name);
  line("-", 52);
  if (!sc) {
    printf("  No suggestions available yet.\n");
    return;
  }
  for (int k = 0; k < sc; k++) {
    const char *s = sg[k].mc >= 3   ? "Strong  "
                    : sg[k].mc == 2 ? "Moderate"
                                    : "Weak    ";
    printf("  [%2d] %-18s | Mutual Friends: %d | %s\n", sg[k].id, sg[k].name,
           sg[k].mc, s);
  }
  line("-", 52);
}
void dfs(int id) {
  int i = idx(id);
  if (i < 0 || vis[i])
    return;
  vis[i] = 1;
  for (Node *c = U[i].adj; c; c = c->next)
    dfs(c->id);
}
void connectivity(int a, int b) {
  if (idx(a) < 0 || idx(b) < 0) {
    printf("  [!] User not found.\n");
    return;
  }
  memset(vis, 0, sizeof(vis));
  dfs(a);
  line("-", 52);
  printf(vis[idx(b)]
             ? "  [+] Users are CONNECTED in the network. (DFS)\n"
             : "  [x] Users are NOT connected -- isolated subgraphs.\n");
  line("-", 52);
}
void shortest(int a, int b) {
  int i1 = idx(a), i2 = idx(b);
  if (i1 < 0 || i2 < 0) {
    printf("  [!] User not found.\n");
    return;
  }
  if (i1 == i2) {
    printf("  [!] Same user -- 0 degrees apart.\n");
    return;
  }
  int q[MAX], fr = 0, bk = 0, par[MAX], found = 0;
  memset(vis, 0, sizeof(vis));
  for (int i = 0; i < MAX; i++)
    par[i] = -1;
  vis[i1] = 1;
  q[bk++] = i1;
  while (fr < bk && !found) {
    int ci = q[fr++];
    for (Node *c = U[ci].adj; c && !found; c = c->next) {
      int ni = idx(c->id);
      if (ni >= 0 && !vis[ni]) {
        vis[ni] = 1;
        par[ni] = ci;
        if (ni == i2)
          found = 1;
        else
          q[bk++] = ni;
      }
    }
  }
  line("-", 54);
  if (!found) {
    printf("  [x] No path -- users are in separate components.\n");
    line("-", 54);
    return;
  }
  int path[MAX], pl = 0, cur = i2;
  while (cur >= 0) {
    path[pl++] = cur;
    cur = par[cur];
  }
  printf("  Shortest Path -- %d degree(s) of separation\n", pl - 1);
  line("-", 54);
  printf("  ");
  for (int i = pl - 1; i >= 0; i--) {
    printf("%s", U[path[i]].name);
    if (i > 0)
      printf(" -> ");
  }
  printf("\n");
  line("-", 54);
}
void influential() {
  if (!N) {
    printf("  Network is empty.\n");
    return;
  }
  int deg[MAX] = {0}, ord[MAX];
  for (int i = 0; i < N; i++) {
    ord[i] = i;
    for (Node *c = U[i].adj; c; c = c->next)
      deg[i]++;
  }
  for (int i = 0; i < N - 1; i++)
    for (int j = 0; j < N - i - 1; j++)
      if (deg[ord[j]] < deg[ord[j + 1]]) {
        int t = ord[j];
        ord[j] = ord[j + 1];
        ord[j + 1] = t;
      }
  line("-", 54);
  printf("  Degree Centrality -- Most Connected Users\n");
  line("-", 54);
  for (int i = 0; i < N; i++) {
    int u = ord[i], d = deg[u];
    printf("  [%2d] %-14s | Friends: %2d | ", U[u].id, U[u].name, d);
    for (int b = 0; b < d && b < 8; b++)
      printf("#");
    if (!d)
      printf("(no friends)");
    printf("\n");
  }
  line("-", 54);
}
void components() {
  if (!N) {
    printf("  Network is empty.\n");
    return;
  }
  memset(vis, 0, sizeof(vis));
  int comp = 0;
  line("-", 54);
  printf("  Connected Components in Network\n");
  line("-", 54);
  for (int i = 0; i < N; i++) {
    if (vis[i])
      continue;
    comp++;
    int bef[MAX];
    memcpy(bef, vis, sizeof(vis));
    dfs(U[i].id);
    printf("  Component %d: ", comp);
    int f = 1;
    for (int j = 0; j < N; j++)
      if (vis[j] && !bef[j]) {
        printf("%s%s", f ? "" : ", ", U[j].name);
        f = 0;
      }
    printf("\n");
  }
  printf("\n  Total: %d component(s) -- ", comp);
  printf(comp == 1 ? "Network is fully connected!\n"
                   : "%d isolated subgraph(s) detected.\n",
         comp - 1);
  line("-", 54);
}
void display() {
  line("=", 54);
  printf("  NETWORK GRAPH  (%d users)\n", N);
  line("=", 54);
  if (!N) {
    printf("  Network is empty.\n");
    return;
  }
  for (int i = 0; i < N; i++) {
    printf("  [%2d] %-14s -> ", U[i].id, U[i].name);
    Node *c = U[i].adj;
    if (!c) {
      printf("(no friends yet)\n");
      continue;
    }
    for (; c; c = c->next) {
      int fi = idx(c->id);
      printf("%s%s", fi >= 0 ? U[fi].name : "?", c->next ? ", " : "");
    }
    printf("\n");
  }
  line("=", 54);
}
void save() {
  FILE *f = fopen(DATA_FILE, "w");
  if (!f) {
    printf("  [!] Cannot open file.\n");
    return;
  }
  fprintf(f, "%d\n", N);
  for (int i = 0; i < N; i++)
    fprintf(f, "%d %s\n", U[i].id, U[i].name);
  for (int i = 0; i < N; i++)
    for (Node *c = U[i].adj; c; c = c->next)
      if (c->id > U[i].id)
        fprintf(f, "E %d %d\n", U[i].id, c->id);
  fclose(f);
  printf("  [+] Network saved to '%s'.\n", DATA_FILE);
}
void load() {
  FILE *f = fopen(DATA_FILE, "r");
  if (!f)
    return;
  int cnt;
  fscanf(f, "%d\n", &cnt);
  for (int i = 0; i < cnt; i++) {
    int id;
    char nm[50];
    fscanf(f, "%d %s\n", &id, nm);
    addUser(id, nm);
  }
  char tk[4];
  while (fscanf(f, "%s", tk) == 1) {
    int a, b;
    fscanf(f, "%d %d", &a, &b);
    addFriend(a, b);
  }
  fclose(f);
  printf("  [+] Network loaded from '%s'.\n", DATA_FILE);
}
void exportDot() {
  FILE *f = fopen("network.dot", "w");
  if (!f) {
    printf("  [!] Cannot write .dot file.\n");
    return;
  }
  fprintf(f,
          "graph SocialNetwork {\n  layout=neato; overlap=false; splines=true; "
          "bgcolor=white; pad=0.4; dpi=150;\n"
          "  graph [label=\"Social Network Graph\\n%d users | Undirected "
          "Graph\" fontsize=20 fontname=\"Arial Bold\" labelloc=t];\n"
          "  node [shape=circle style=filled fillcolor=\"#d0ebff\" "
          "color=\"#1971c2\" penwidth=2 fontsize=11 fontname=\"Arial\" "
          "width=1.0];\n"
          "  edge [color=\"#495057\" penwidth=1.5 len=2.2];\n\n",
          N);
  for (int i = 0; i < N; i++)
    fprintf(f, "  %d [label=\"%s\\n(ID:%d)\"];\n", U[i].id, U[i].name, U[i].id);
  fprintf(f, "\n");
  for (int i = 0; i < N; i++)
    for (Node *c = U[i].adj; c; c = c->next)
      if (c->id > U[i].id)
        fprintf(f, "  %d -- %d;\n", U[i].id, c->id);
  fprintf(f, "}\n");
  fclose(f);
  printf("  [+] Exported to 'network.dot'\n");
  if (system("dot -Tpng network.dot -o network.png") == 0)
    printf("  [+] Graph image saved to 'network.png'\n");
  else
    printf("  [!] Graphviz not found -- install it to generate images.\n");
}
void menu() {
  printf("\n  ================================================\n"
         "   SOCIAL NETWORK ANALYSIS SYSTEM\n"
         "      Graph-Based Friend Recommendation\n"
         "  ================================================\n"
         "    1. Add User              2. Add Friendship\n"
         "    3. View Network          4. Suggestions  [BFS L2]\n"
         "    5. Connectivity   [DFS]  6. Shortest Path [BFS]\n"
         "    7. Most Influential      8. Components\n"
         "    9. Export + Image (.png)  10. Save Network\n"
         "   11. Delete Friend          0. Exit\n"
         "  ------------------------------------------------\n  -> Choice: ");
}
int main() {
  load();
  int ch, id, id2;
  char nm[50];
  while (1) {
    menu();
    if (scanf("%d", &ch) != 1) {
      while (getchar() != '\n')
        ;
      continue;
    }
    switch (ch) {
    case 0:
      save();
      printf("\n  Goodbye! Data saved.\n\n");
      return 0;
    case 1:
      printf("  User ID : ");
      scanf("%d", &id);
      printf("  Name    : ");
      scanf("%49s", nm);
      addUser(id, nm);
      break;
    case 2:
      printf("  User ID 1: ");
      scanf("%d", &id);
      printf("  User ID 2: ");
      scanf("%d", &id2);
      addFriend(id, id2);
      break;
    case 3:
      display();
      break;
    case 4:
      printf("  User ID : ");
      scanf("%d", &id);
      suggest(id);
      break;
    case 5:
      printf("  User ID 1: ");
      scanf("%d", &id);
      printf("  User ID 2: ");
      scanf("%d", &id2);
      connectivity(id, id2);
      break;
    case 6:
      printf("  User ID 1: ");
      scanf("%d", &id);
      printf("  User ID 2: ");
      scanf("%d", &id2);
      shortest(id, id2);
      break;
    case 7:
      influential();
      break;
    case 8:
      components();
      break;
    case 9:
      exportDot();
      break;
    case 10:
      save();
      break;
    case 11:
      printf("  User ID 1: ");
      scanf("%d", &id);
      printf("  User ID 2: ");
      scanf("%d", &id2);
      delFriend(id, id2);
      break;
    default:
      printf("  [!] Invalid option.\n");
    }
  }
}
