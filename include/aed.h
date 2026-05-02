#ifndef AED_H
#define AED_H

#include <stdbool.h>
#include <stddef.h>

#define AED_INF 1e15

/* =========================
 * Arbol binario (Practica 1)
 * ========================= */
typedef struct BNode
{
    int value;
    struct BNode *left;
    struct BNode *right;
    struct BNode *parent;
} BNode;

typedef enum ExprKind
{
    EXPR_OPERAND = 0,
    EXPR_OPERATOR = 1
} ExprKind;

typedef struct ExprNode
{
    ExprKind kind;
    double operand;
    char op;
    struct ExprNode *left;
    struct ExprNode *right;
} ExprNode;

typedef struct AbinArrayNode
{
    bool used;
    int value;
    int parent_idx;
    int left_idx;
    int right_idx;
} AbinArrayNode;

typedef struct AbinArray
{
    AbinArrayNode *nodes;
    size_t size;
} AbinArray;

size_t abin_count_nodes(const BNode *root);
int abin_height(const BNode *root);
int abin_depth_of_node(const BNode *node);
int abin_height_of_node(const BNode *node);
int abin_imbalance_level(const BNode *root);
bool abin_is_pseudocomplete(const BNode *root);
bool abin_are_similar(const BNode *a, const BNode *b);
BNode *abin_mirror_copy(const BNode *root, BNode *parent);
double expr_eval(const ExprNode *root);
AbinArray abin_to_inorder_array(const BNode *root);
void abin_array_free(AbinArray *arr);
void abin_free(BNode *root);

/* =========================
 * Arbol general (Practica 4)
 * ========================= */
typedef struct GNode
{
    int value;
    struct GNode *first_child;
    struct GNode *next_sibling;
    struct GNode *parent;
} GNode;

int agen_degree(const GNode *root);
int agen_depth_of_node(const GNode *node);
int agen_imbalance(const GNode *root);
void agen_prune_at_value(GNode **root, int x);
void agen_free(GNode *root);

/* =========================
 * ABB / Conjuntos (Practica 4)
 * ========================= */
typedef struct BSTNode
{
    int key;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

void bst_insert(BSTNode **root, int key);
bool bst_contains(const BSTNode *root, int key);
void bst_delete_subtree(BSTNode **root, int key);
BNode *bst_to_abin_copy(const BSTNode *root, BNode *parent);
void bst_balance(BSTNode **root);
BSTNode *bst_union_balanced(const BSTNode *a, const BSTNode *b);
BSTNode *bst_intersection_balanced(const BSTNode *a, const BSTNode *b);
BSTNode *bst_diamond_balanced(const BSTNode *a, const BSTNode *b);
void bst_free(BSTNode *root);

/* =========================
 * Monticulos y especiales (Practica 4)
 * ========================= */
typedef struct IntHeap
{
    int *data;
    size_t size;
    size_t cap;
} IntHeap;

void minheap_init(IntHeap *h);
void minheap_push(IntHeap *h, int x);
bool minheap_remove_value(IntHeap *h, int x);
void minheap_free(IntHeap *h);

bool minmax_heap_is_valid(const int *a, size_t n);
bool minmax_heap_delete_max(int *a, size_t *n);
bool is_strictly_ternary(const GNode *root);

typedef enum Pixel
{
    PIXEL_WHITE = 0,
    PIXEL_BLACK = 1,
    PIXEL_MIXED = 2
} Pixel;

typedef struct QuadNode
{
    Pixel color;
    struct QuadNode *child[4];
} QuadNode;

double quadtree_black_ratio(const QuadNode *root, int k);
void quadtree_free(QuadNode *root);

/* =========================
 * Grafos (Practicas 2 y 3)
 * ========================= */
typedef struct GraphM
{
    size_t n;
    double *w;
} GraphM;

typedef struct EdgeNode
{
    int to;
    double w;
    struct EdgeNode *next;
} EdgeNode;

typedef struct GraphL
{
    size_t n;
    EdgeNode **adj;
} GraphL;

typedef struct DijkstraResult
{
    double *dist;
    int *pred;
} DijkstraResult;

typedef struct PathAnswer
{
    double cost;
    int origin;
    int dest;
} PathAnswer;

typedef struct Coord
{
    int r;
    int c;
} Coord;

typedef struct Bridge
{
    int island_a;
    int city_a;
    int island_b;
    int city_b;
} Bridge;

GraphM graphm_create(size_t n);
void graphm_free(GraphM *g);
void graphm_set(GraphM *g, size_t i, size_t j, double c);
double graphm_get(const GraphM *g, size_t i, size_t j);

GraphL graphl_create(size_t n);
void graphl_add_edge(GraphL *g, int u, int v, double w);
void graphl_free(GraphL *g);

DijkstraResult dijkstra_matrix(const GraphM *g, int src);
DijkstraResult dijkstra_inverse_matrix(const GraphM *g, int dst);
DijkstraResult dijkstra_list(const GraphL *g, int src);
void dijkstra_result_free(DijkstraResult *r);

bool graph_is_acyclic_directed(const GraphM *g);
void floyd_matrix(const GraphM *g, double *dist_out);

PathAnswer graph_pseudocenter(const GraphM *g);
PathAnswer max_cost_trip_dag(const GraphM *g);

bool labyrinth_shortest_path(int n, const bool *blocked, Coord start, Coord end, int *distance_out);

double distribution_total_min_cost(const GraphM *g, int warehouse, const double *demand);
double cement_distribution_cost(const GraphM *g, int capital, const double *demand, double truck_unit_cost);

double best_mixed_trip(const GraphM *road, const GraphM *rail, const GraphM *air, int src, int dst);
double best_two_mode_trip_one_transfer(const GraphM *train, const GraphM *bus, int src, int dst);
double best_two_mode_trip_unlimited(const GraphM *a, const GraphM *b, int src, int dst);
double best_two_mode_with_taxi(const GraphM *a, const GraphM *b, int src, int dst, double taxi_cost);
double best_three_mode_with_taxi(const GraphM *a, const GraphM *b, const GraphM *c, int src, int dst, double taxi_cost);

double archipelago_cost_with_bridges(const GraphM *islands, size_t islands_count, const Bridge *bridges, size_t bridge_count);
Bridge best_single_bridge_two_islands(const GraphM *fobos, const GraphM *deimos, const int *coastal_f, size_t nf, const int *coastal_d, size_t nd);

double best_two_bridges_three_islands(const GraphM *i1, const GraphM *i2, const GraphM *i3,
                                      const int *c1, size_t nc1, const int *c2, size_t nc2,
                                      const int *c3, size_t nc3,
                                      Bridge *out_b1, Bridge *out_b2);

#endif
