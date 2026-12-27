/*
  Social Network Analysis & Friend Recommendation
  Data Structure: Undirected Graph (Adjacency List)
  Algorithms: BFS (Suggestions) + DFS (Connectivity)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define CYAN "\033[1;36m"
#define MAGENTA "\033[1;35m"
#define WHITE "\033[1;37m"
#define RESET "\033[0m"
#define MAX_USERS 50
#define DATA_FILE "network.dat"

typedef struct Node {
  int userID;
  struct Node *next;
} Node;
typedef struct {
  int id;
  char name[50];
  Node *friends;
} User;
typedef struct {
  int userID;
  char name[50];
  int mutualCount;
} Suggestion;

User users[MAX_USERS];
int userCount = 0;
int visited[MAX_USERS]; /* used by DFS */

int findIndex(int id) {
  for (int i = 0; i < userCount; i++) {
    if (users[i].id == id)
      return i;
  }
  return -1;
}

Node *createNode(int id) {
  Node *n = (Node *)malloc(sizeof(Node));
  n->userID = id;
  n->next = NULL;
  return n;
}

int areFriends(int id1, int id2) {
  int i = findIndex(id1);
  if (i == -1)
    return 0;
  for (Node *c = users[i].friends; c; c = c->next) {
    if (c->userID == id2)
      return 1;
  }
  return 0;
}

void printLine(const char *seg, int repeat) {
  printf(CYAN);
  for (int i = 0; i < repeat; i++)
    printf("%s", seg);
  printf(RESET "\n");
}

void addUser(int id, const char *name) {
  if (findIndex(id) != -1) {
    printf(RED "  [!] ID %d exists.\n" RESET, id);
    return;
  }
  if (userCount >= MAX_USERS) {
    printf(RED "  [!] Network full.\n" RESET);
    return;
  }
  users[userCount].id = id;
  users[userCount].friends = NULL;
  strncpy(users[userCount].name, name, 49);
  userCount++;
  printf(GREEN "  [✓] '%s' (ID:%d) added to network.\n" RESET, name, id);
}

void addFriendship(int id1, int id2) {
  if (id1 == id2) {
    printf(RED "  [!] Cannot befriend yourself.\n" RESET);
    return;
  }
  if (areFriends(id1, id2)) {
    printf(YELLOW "  [!] Already friends.\n" RESET);
    return;
  }
  int i1 = findIndex(id1), i2 = findIndex(id2);
  if (i1 == -1 || i2 == -1) {
    printf(RED "  [!] User not found.\n" RESET);
    return;
  }
  Node *n1 = createNode(id2);
  n1->next = users[i1].friends;
  users[i1].friends = n1;
  Node *n2 = createNode(id1);
  n2->next = users[i2].friends;
  users[i2].friends = n2;
  printf(GREEN "  [✓] %s ↔ %s are now friends.\n" RESET, users[i1].name,
         users[i2].name);
}

void deleteFriend(int id1, int id2) {
  int i1 = findIndex(id1), i2 = findIndex(id2);
  if (i1 == -1 || i2 == -1) {
    printf(RED "  [!] User not found.\n" RESET);
    return;
  }
  if (!areFriends(id1, id2)) {
    printf(YELLOW "  [!] Not friends.\n" RESET);
    return;
  }

  Node *prev = NULL, *curr = users[i1].friends;
  while (curr && curr->userID != id2) {
    prev = curr;
    curr = curr->next;
  }
  if (curr) {
    if (prev)
      prev->next = curr->next;
    else
      users[i1].friends = curr->next;
    free(curr);
  }

  prev = NULL;
  curr = users[i2].friends;
  while (curr && curr->userID != id1) {
    prev = curr;
    curr = curr->next;
  }
  if (curr) {
    if (prev)
      prev->next = curr->next;
    else
      users[i2].friends = curr->next;
    free(curr);
  }
  printf(GREEN "  [✓] Friendship between %s and %s deleted.\n" RESET,
         users[i1].name, users[i2].name);
}

void generateSuggestions(int userID) {
  int idx = findIndex(userID);
  if (idx == -1) {
    printf(RED "  [!] User not found.\n" RESET);
    return;
  }

  Suggestion sugg[MAX_USERS];
  int suggCount = 0;
  for (Node *f = users[idx].friends; f; f = f->next) {
    int fi = findIndex(f->userID);
    if (fi == -1)
      continue;
    for (Node *ff = users[fi].friends; ff; ff = ff->next) {
      int cid = ff->userID;
      if (cid == userID || areFriends(userID, cid))
        continue;
      int found = 0;
      for (int k = 0; k < suggCount; k++) {
        if (sugg[k].userID == cid) {
          sugg[k].mutualCount++;
          found = 1;
          break;
        }
      }
      if (!found) {
        int ci = findIndex(cid);
        sugg[suggCount].userID = cid;
        sugg[suggCount].mutualCount = 1;
        strncpy(sugg[suggCount].name, ci != -1 ? users[ci].name : "?", 49);
        suggCount++;
      }
    }
  }

  for (int i = 0; i < suggCount - 1; i++) {
    for (int j = 0; j < suggCount - i - 1; j++) {
      if (sugg[j].mutualCount < sugg[j + 1].mutualCount) {
        Suggestion tmp = sugg[j];
        sugg[j] = sugg[j + 1];
        sugg[j + 1] = tmp;
      }
    }
  }

  printLine("-", 52);
  printf(MAGENTA "  🔍 Suggestions for %s (BFS Level-2)\n" RESET,
         users[idx].name);
  printLine("-", 52);

  if (suggCount == 0) {
    printf(YELLOW "  No suggestions available yet.\n" RESET);
    return;
  }

  for (int i = 0; i < suggCount; i++) {
    const char *str = sugg[i].mutualCount >= 3   ? GREEN "★★★ Strong  "
                      : sugg[i].mutualCount == 2 ? YELLOW "★★☆ Moderate"
                                                 : RED "★☆☆ Weak    ";
    printf("  " CYAN "[%2d]" RESET " %-18s | Mutual Friends: " WHITE "%d" RESET
           " | %s" RESET "\n",
           sugg[i].userID, sugg[i].name, sugg[i].mutualCount, str);
  }
  printLine("-", 52);
}

void dfs(int id) {
  int i = findIndex(id);
  if (i == -1 || visited[i])
    return;
  visited[i] = 1;
  for (Node *c = users[i].friends; c; c = c->next)
    dfs(c->userID);
}

void checkConnectivity(int id1, int id2) {
  if (findIndex(id1) == -1 || findIndex(id2) == -1) {
    printf(RED "  [!] User not found.\n" RESET);
    return;
  }
  memset(visited, 0, sizeof(visited));
  dfs(id1);
  printLine("-", 52);
  if (visited[findIndex(id2)])
    printf(GREEN "  [✓] Users are CONNECTED in the network. (DFS)\n" RESET);
  else
    printf(RED "  [✗] Users are NOT connected — isolated subgraphs.\n" RESET);
  printLine("-", 52);
}

void displayNetwork() {
  printLine("=", 54);
  printf(CYAN "  📊 NETWORK GRAPH  (%d users)\n" RESET, userCount);
  printLine("=", 54);
  if (userCount == 0) {
    printf(YELLOW "  Network is empty.\n" RESET);
    return;
  }

  for (int i = 0; i < userCount; i++) {
    printf(WHITE "  [%2d] %-14s" RESET " → ", users[i].id, users[i].name);
    Node *c = users[i].friends;
    if (!c) {
      printf(YELLOW "(no friends yet)\n" RESET);
      continue;
    }
    for (; c; c = c->next) {
      int fi = findIndex(c->userID);
      printf(GREEN "%s" RESET "%s", fi != -1 ? users[fi].name : "?",
             c->next ? ", " : "");
    }
    printf("\n");
  }
  printLine("=", 54);
}

void saveData() {
  FILE *fp = fopen(DATA_FILE, "w");
  if (!fp) {
    printf(RED "  [!] Cannot open file.\n" RESET);
    return;
  }
  fprintf(fp, "%d\n", userCount);
  for (int i = 0; i < userCount; i++)
    fprintf(fp, "%d %s\n", users[i].id, users[i].name);
  for (int i = 0; i < userCount; i++) {
    for (Node *c = users[i].friends; c; c = c->next) {
      if (c->userID > users[i].id)
        fprintf(fp, "E %d %d\n", users[i].id, c->userID);
    }
  }
  fclose(fp);
  printf(GREEN "  [✓] Network saved to '%s'.\n" RESET, DATA_FILE);
}

void loadData() {
  FILE *fp = fopen(DATA_FILE, "r");
  if (!fp)
    return;
  int count;
  fscanf(fp, "%d\n", &count);
  for (int i = 0; i < count; i++) {
    int id;
    char name[50];
    fscanf(fp, "%d %s\n", &id, name);
    addUser(id, name);
  }
  char tok[4];
  while (fscanf(fp, "%s", tok) == 1) {
    int a, b;
    fscanf(fp, "%d %d", &a, &b);
    addFriendship(a, b);
  }
  fclose(fp);
  printf(GREEN "  [✓] Network loaded from '%s'.\n" RESET, DATA_FILE);
}

void exportDot() {
  FILE *fp = fopen("network.dot", "w");
  if (!fp) {
    printf(RED "  [!] Cannot write .dot file.\n" RESET);
    return;
  }
  fprintf(
      fp,
      "graph SocialNetwork {\n  layout=neato; overlap=false; splines=true; "
      "bgcolor=white; pad=0.4; dpi=150;\n"
      "  graph [label=\"Social Network Graph\\n%d users | Undirected Graph\"\n"
      "         fontsize=20 fontname=\"Arial Bold\" labelloc=t];\n"
      "  node [shape=circle style=filled fillcolor=\"#d0ebff\" "
      "color=\"#1971c2\"\n"
      "         penwidth=2 fontsize=11 fontname=\"Arial\" width=1.0];\n"
      "  edge [color=\"#495057\" penwidth=1.5 len=2.2];\n\n",
      userCount);
  for (int i = 0; i < userCount; i++) {
    fprintf(fp, "  %d [label=\"%s\\n(ID:%d)\"];\n", users[i].id, users[i].name,
            users[i].id);
  }
  fprintf(fp, "\n");
  for (int i = 0; i < userCount; i++) {
    for (Node *c = users[i].friends; c; c = c->next) {
      if (c->userID > users[i].id)
        fprintf(fp, "  %d -- %d;\n", users[i].id, c->userID);
    }
  }
  fprintf(fp, "}\n");
  fclose(fp);
  printf(GREEN "  [✓] Exported to 'network.dot'\n" RESET);
}

void printMenu() {
  printf(CYAN "\n  ==============================================\n");
  printf("  " MAGENTA " 🌐  SOCIAL NETWORK ANALYSIS SYSTEM\n" CYAN);
  printf("  " WHITE "    Graph-Based Friend Recommendation\n" CYAN);
  printf("  ==============================================\n" RESET);
  printf(CYAN "  -------------------------------------\n");
  printf("  " WHITE "  1. Add User            2. Add Friendship\n");
  printf("  " WHITE "  3. View Network        " GREEN "4. Suggestions [BFS]\n");
  printf("  " GREEN "  5. Connectivity [DFS]  " BLUE "6. Export (.dot)\n");
  printf("  " YELLOW "  7. Save Network        " RED "8. Delete Friend\n");
  printf("  " WHITE "  0. Exit\n");
  printf(CYAN "  -------------------------------------\n" RESET);
  printf(WHITE "  → Choice: " RESET);
}

int main() {
  loadData();
  int choice, id, id2;
  char name[50];

  while (1) {
    printMenu();
    if (scanf("%d", &choice) != 1) {
      while (getchar() != '\n')
        ;
      continue;
    }

    switch (choice) {
    case 0:
      saveData();
      printf(GREEN "\n  Goodbye! Data saved. 👋\n\n" RESET);
      return 0;
    case 1:
      printf(WHITE "  User ID : " RESET);
      scanf("%d", &id);
      printf(WHITE "  Name    : " RESET);
      scanf("%49s", name);
      addUser(id, name);
      break;
    case 2:
      printf(WHITE "  User ID 1: " RESET);
      scanf("%d", &id);
      printf(WHITE "  User ID 2: " RESET);
      scanf("%d", &id2);
      addFriendship(id, id2);
      break;
    case 3:
      displayNetwork();
      break;
    case 4:
      printf(WHITE "  User ID : " RESET);
      scanf("%d", &id);
      generateSuggestions(id);
      break;
    case 5:
      printf(WHITE "  User ID 1: " RESET);
      scanf("%d", &id);
      printf(WHITE "  User ID 2: " RESET);
      scanf("%d", &id2);
      checkConnectivity(id, id2);
      break;
    case 6:
      exportDot();
      break;
    case 7:
      saveData();
      break;
    case 8:
      printf(WHITE "  User ID 1: " RESET);
      scanf("%d", &id);
      printf(WHITE "  User ID 2: " RESET);
      scanf("%d", &id2);
      deleteFriend(id, id2);
      break;
    default:
      printf(RED "  [!] Invalid option.\n" RESET);
    }
  }
}
