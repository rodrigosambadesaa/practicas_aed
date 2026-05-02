#include "aed.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================
 * Utilidades internas
 * ========================= */
static int max_int(int a, int b) { return (a > b) ? a : b; }
static int min_int(int a, int b) { return (a < b) ? a : b; }

static void *xcalloc(size_t n, size_t s)
{
    void *p = calloc(n, s);
    if (!p)
    {
        fprintf(stderr, "Error: sin memoria.\n");
        exit(1);
    }
    return p;
}

/* =========================
 * Practica 1: arbol binario
 * ========================= */
size_t abin_count_nodes(const BNode *root)
{
    if (!root)
        return 0;
    return 1 + abin_count_nodes(root->left) + abin_count_nodes(root->right);
}

int abin_height(const BNode *root)
{
    if (!root)
        return -1;
    return 1 + max_int(abin_height(root->left), abin_height(root->right));
}

int abin_depth_of_node(const BNode *node)
{
    int d = 0;
    while (node && node->parent)
    {
        d++;
        node = node->parent;
    }
    return d;
}

int abin_height_of_node(const BNode *node)
{
    return abin_height(node);
}

static int imbalance_dfs(const BNode *node, int *best)
{
    if (!node)
        return -1;
    int hl = imbalance_dfs(node->left, best);
    int hr = imbalance_dfs(node->right, best);
    int cur = abs(hl - hr);
    if (cur > *best)
        *best = cur;
    return 1 + max_int(hl, hr);
}

int abin_imbalance_level(const BNode *root)
{
    int best = 0;
    imbalance_dfs(root, &best);
    return best;
}

static bool pseudocomplete_dfs(const BNode *node, int level, int target_level)
{
    if (!node)
        return true;
    if (level == target_level)
    {
        bool l = node->left != NULL;
        bool r = node->right != NULL;
        return (l && r) || (!l && !r);
    }
    return pseudocomplete_dfs(node->left, level + 1, target_level) &&
           pseudocomplete_dfs(node->right, level + 1, target_level);
}

bool abin_is_pseudocomplete(const BNode *root)
{
    int h = abin_height(root);
    if (h <= 0)
        return true;
    return pseudocomplete_dfs(root, 0, h - 1);
}

bool abin_are_similar(const BNode *a, const BNode *b)
{
    if (!a && !b)
        return true;
    if (!a || !b)
        return false;
    return abin_are_similar(a->left, b->left) && abin_are_similar(a->right, b->right);
}

BNode *abin_mirror_copy(const BNode *root, BNode *parent)
{
    if (!root)
        return NULL;
    BNode *n = (BNode *)xcalloc(1, sizeof(BNode));
    n->value = root->value;
    n->parent = parent;
    n->left = abin_mirror_copy(root->right, n);
    n->right = abin_mirror_copy(root->left, n);
    return n;
}

double expr_eval(const ExprNode *root)
{
    if (!root)
        return 0.0;
    if (root->kind == EXPR_OPERAND)
        return root->operand;
    double a = expr_eval(root->left);
    double b = expr_eval(root->right);
    switch (root->op)
    {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        return (b == 0.0) ? AED_INF : (a / b);
    default:
        return 0.0;
    }
}

static void inorder_collect(const BNode *root, const BNode **arr, size_t *idx)
{
    if (!root)
        return;
    inorder_collect(root->left, arr, idx);
    arr[*idx] = root;
    (*idx)++;
    inorder_collect(root->right, arr, idx);
}

AbinArray abin_to_inorder_array(const BNode *root)
{
    AbinArray out = {0};
    size_t n = abin_count_nodes(root);
    out.size = n;
    if (n == 0)
        return out;

    out.nodes = (AbinArrayNode *)xcalloc(n, sizeof(AbinArrayNode));
    const BNode **order = (const BNode **)xcalloc(n, sizeof(BNode *));
    size_t idx = 0;
    inorder_collect(root, order, &idx);

    for (size_t i = 0; i < n; i++)
    {
        out.nodes[i].used = true;
        out.nodes[i].value = order[i]->value;
        out.nodes[i].parent_idx = -1;
        out.nodes[i].left_idx = -1;
        out.nodes[i].right_idx = -1;
    }

    for (size_t i = 0; i < n; i++)
    {
        const BNode *p = order[i]->parent;
        if (!p)
            continue;
        for (size_t j = 0; j < n; j++)
        {
            if (order[j] == p)
            {
                out.nodes[i].parent_idx = (int)j;
                if (p->left == order[i])
                    out.nodes[j].left_idx = (int)i;
                if (p->right == order[i])
                    out.nodes[j].right_idx = (int)i;
                break;
            }
        }
    }

    free(order);
    return out;
}

void abin_array_free(AbinArray *arr)
{
    if (!arr)
        return;
    free(arr->nodes);
    arr->nodes = NULL;
    arr->size = 0;
}

void abin_free(BNode *root)
{
    if (!root)
        return;
    abin_free(root->left);
    abin_free(root->right);
    free(root);
}

/* =========================
 * Practica 4: arbol general
 * ========================= */
static int degree_dfs(const GNode *root, int *best)
{
    if (!root)
        return 0;
    int children = 0;
    for (const GNode *c = root->first_child; c; c = c->next_sibling)
    {
        children++;
        degree_dfs(c, best);
    }
    if (children > *best)
        *best = children;
    return *best;
}

int agen_degree(const GNode *root)
{
    int best = 0;
    degree_dfs(root, &best);
    return best;
}

int agen_depth_of_node(const GNode *node)
{
    int d = 0;
    while (node && node->parent)
    {
        d++;
        node = node->parent;
    }
    return d;
}

static int agen_imbalance_dfs(const GNode *root, int *best)
{
    if (!root)
        return -1;
    int maxh = -1;
    int minh = 1 << 30;
    bool has_children = false;

    for (const GNode *c = root->first_child; c; c = c->next_sibling)
    {
        int h = agen_imbalance_dfs(c, best);
        has_children = true;
        maxh = max_int(maxh, h);
        minh = min_int(minh, h);
    }

    int cur = has_children ? (maxh - minh) : 0;
    if (cur > *best)
        *best = cur;
    return has_children ? (1 + maxh) : 0;
}

int agen_imbalance(const GNode *root)
{
    int best = 0;
    agen_imbalance_dfs(root, &best);
    return best;
}

static void agen_free_subtree(GNode *root)
{
    if (!root)
        return;
    GNode *c = root->first_child;
    while (c)
    {
        GNode *next = c->next_sibling;
        agen_free_subtree(c);
        c = next;
    }
    free(root);
}

static bool agen_prune_rec(GNode **rootp, int x)
{
    GNode *root = *rootp;
    if (!root)
        return false;
    if (root->value == x)
    {
        agen_free_subtree(root);
        *rootp = NULL;
        return true;
    }

    GNode *prev = NULL;
    GNode *cur = root->first_child;
    while (cur)
    {
        GNode *next = cur->next_sibling;
        GNode *tmp = cur;
        if (agen_prune_rec(&tmp, x))
        {
            if (prev)
                prev->next_sibling = next;
            else
                root->first_child = next;
            return true;
        }
        prev = cur;
        cur = next;
    }

    return false;
}

void agen_prune_at_value(GNode **root, int x)
{
    if (!root)
        return;
    (void)agen_prune_rec(root, x);
}

void agen_free(GNode *root)
{
    agen_free_subtree(root);
}

/* =========================
 * Practica 4: ABB y conjuntos
 * ========================= */
static BSTNode *bst_new(int key)
{
    BSTNode *n = (BSTNode *)xcalloc(1, sizeof(BSTNode));
    n->key = key;
    return n;
}

void bst_insert(BSTNode **root, int key)
{
    if (!*root)
    {
        *root = bst_new(key);
        return;
    }
    if (key < (*root)->key)
        bst_insert(&(*root)->left, key);
    else if (key > (*root)->key)
        bst_insert(&(*root)->right, key);
}

bool bst_contains(const BSTNode *root, int key)
{
    while (root)
    {
        if (key < root->key)
            root = root->left;
        else if (key > root->key)
            root = root->right;
        else
            return true;
    }
    return false;
}

void bst_delete_subtree(BSTNode **root, int key)
{
    if (!root || !*root)
        return;
    if (key < (*root)->key)
    {
        bst_delete_subtree(&(*root)->left, key);
    }
    else if (key > (*root)->key)
    {
        bst_delete_subtree(&(*root)->right, key);
    }
    else
    {
        bst_free(*root);
        *root = NULL;
    }
}

BNode *bst_to_abin_copy(const BSTNode *root, BNode *parent)
{
    if (!root)
        return NULL;
    BNode *n = (BNode *)xcalloc(1, sizeof(BNode));
    n->value = root->key;
    n->parent = parent;
    n->left = bst_to_abin_copy(root->left, n);
    n->right = bst_to_abin_copy(root->right, n);
    return n;
}

static size_t bst_count(const BSTNode *root)
{
    if (!root)
        return 0;
    return 1 + bst_count(root->left) + bst_count(root->right);
}

static void bst_inorder(const BSTNode *root, int *arr, size_t *k)
{
    if (!root)
        return;
    bst_inorder(root->left, arr, k);
    arr[(*k)++] = root->key;
    bst_inorder(root->right, arr, k);
}

static BSTNode *bst_build_balanced(const int *arr, int lo, int hi)
{
    if (lo > hi)
        return NULL;
    int mid = lo + (hi - lo) / 2;
    BSTNode *r = bst_new(arr[mid]);
    r->left = bst_build_balanced(arr, lo, mid - 1);
    r->right = bst_build_balanced(arr, mid + 1, hi);
    return r;
}

void bst_balance(BSTNode **root)
{
    if (!root || !*root)
        return;
    size_t n = bst_count(*root);
    int *arr = (int *)xcalloc(n, sizeof(int));
    size_t k = 0;
    bst_inorder(*root, arr, &k);
    bst_free(*root);
    *root = bst_build_balanced(arr, 0, (int)n - 1);
    free(arr);
}

static BSTNode *bst_from_sorted_unique(const int *arr, size_t n)
{
    if (n == 0)
        return NULL;
    return bst_build_balanced(arr, 0, (int)n - 1);
}

BSTNode *bst_union_balanced(const BSTNode *a, const BSTNode *b)
{
    size_t na = bst_count(a), nb = bst_count(b);
    int *aa = (int *)xcalloc(na ? na : 1, sizeof(int));
    int *bb = (int *)xcalloc(nb ? nb : 1, sizeof(int));
    size_t ia = 0, ib = 0;
    bst_inorder(a, aa, &ia);
    bst_inorder(b, bb, &ib);

    int *u = (int *)xcalloc(na + nb + 1, sizeof(int));
    size_t i = 0, j = 0, k = 0;
    while (i < na || j < nb)
    {
        int v;
        if (j >= nb || (i < na && aa[i] < bb[j]))
            v = aa[i++];
        else if (i >= na || bb[j] < aa[i])
            v = bb[j++];
        else
        {
            v = aa[i];
            i++;
            j++;
        }
        if (k == 0 || u[k - 1] != v)
            u[k++] = v;
    }

    BSTNode *res = bst_from_sorted_unique(u, k);
    free(aa);
    free(bb);
    free(u);
    return res;
}

BSTNode *bst_intersection_balanced(const BSTNode *a, const BSTNode *b)
{
    size_t na = bst_count(a), nb = bst_count(b);
    int *aa = (int *)xcalloc(na ? na : 1, sizeof(int));
    int *bb = (int *)xcalloc(nb ? nb : 1, sizeof(int));
    size_t ia = 0, ib = 0;
    bst_inorder(a, aa, &ia);
    bst_inorder(b, bb, &ib);

    int *u = (int *)xcalloc((na < nb ? na : nb) + 1, sizeof(int));
    size_t i = 0, j = 0, k = 0;
    while (i < na && j < nb)
    {
        if (aa[i] < bb[j])
            i++;
        else if (bb[j] < aa[i])
            j++;
        else
        {
            if (k == 0 || u[k - 1] != aa[i])
                u[k++] = aa[i];
            i++;
            j++;
        }
    }

    BSTNode *res = bst_from_sorted_unique(u, k);
    free(aa);
    free(bb);
    free(u);
    return res;
}

BSTNode *bst_diamond_balanced(const BSTNode *a, const BSTNode *b)
{
    size_t na = bst_count(a), nb = bst_count(b);
    int *aa = (int *)xcalloc(na ? na : 1, sizeof(int));
    int *bb = (int *)xcalloc(nb ? nb : 1, sizeof(int));
    size_t ia = 0, ib = 0;
    bst_inorder(a, aa, &ia);
    bst_inorder(b, bb, &ib);

    int *u = (int *)xcalloc(na + nb + 1, sizeof(int));
    size_t i = 0, j = 0, k = 0;
    while (i < na || j < nb)
    {
        if (j >= nb || (i < na && aa[i] < bb[j]))
        {
            int v = aa[i++];
            if (!bst_contains(b, v))
                u[k++] = v;
        }
        else if (i >= na || bb[j] < aa[i])
        {
            int v = bb[j++];
            if (!bst_contains(a, v))
                u[k++] = v;
        }
        else
        {
            i++;
            j++;
        }
    }

    BSTNode *res = bst_from_sorted_unique(u, k);
    free(aa);
    free(bb);
    free(u);
    return res;
}

void bst_free(BSTNode *root)
{
    if (!root)
        return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}

/* =========================
 * Monticulos y especiales
 * ========================= */
void minheap_init(IntHeap *h)
{
    h->data = NULL;
    h->size = 0;
    h->cap = 0;
}

static void minheap_reserve(IntHeap *h, size_t cap)
{
    if (cap <= h->cap)
        return;
    int *p = (int *)realloc(h->data, cap * sizeof(int));
    if (!p)
    {
        fprintf(stderr, "Error: sin memoria.\n");
        exit(1);
    }
    h->data = p;
    h->cap = cap;
}

void minheap_push(IntHeap *h, int x)
{
    if (h->size == h->cap)
        minheap_reserve(h, h->cap ? h->cap * 2 : 8);
    size_t i = h->size++;
    h->data[i] = x;
    while (i > 0)
    {
        size_t p = (i - 1) / 2;
        if (h->data[p] <= h->data[i])
            break;
        int t = h->data[p];
        h->data[p] = h->data[i];
        h->data[i] = t;
        i = p;
    }
}

static void minheap_sift_down(IntHeap *h, size_t i)
{
    while (1)
    {
        size_t l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < h->size && h->data[l] < h->data[m])
            m = l;
        if (r < h->size && h->data[r] < h->data[m])
            m = r;
        if (m == i)
            break;
        int t = h->data[i];
        h->data[i] = h->data[m];
        h->data[m] = t;
        i = m;
    }
}

bool minheap_remove_value(IntHeap *h, int x)
{
    size_t pos = h->size;
    for (size_t i = 0; i < h->size; i++)
    {
        if (h->data[i] == x)
        {
            pos = i;
            break;
        }
    }
    if (pos == h->size)
        return false;

    h->data[pos] = h->data[h->size - 1];
    h->size--;
    if (pos < h->size)
    {
        if (pos > 0 && h->data[pos] < h->data[(pos - 1) / 2])
        {
            while (pos > 0)
            {
                size_t p = (pos - 1) / 2;
                if (h->data[p] <= h->data[pos])
                    break;
                int t = h->data[p];
                h->data[p] = h->data[pos];
                h->data[pos] = t;
                pos = p;
            }
        }
        else
        {
            minheap_sift_down(h, pos);
        }
    }
    return true;
}

void minheap_free(IntHeap *h)
{
    free(h->data);
    h->data = NULL;
    h->size = h->cap = 0;
}

static bool is_min_level(size_t idx)
{
    size_t level = 0;
    size_t x = idx + 1;
    while (x >>= 1)
        level++;
    return (level % 2) == 0;
}

bool minmax_heap_is_valid(const int *a, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        size_t l = 2 * i + 1, r = 2 * i + 2;
        bool minl = is_min_level(i);
        if (l < n)
        {
            if (minl && a[i] > a[l])
                return false;
            if (!minl && a[i] < a[l])
                return false;
        }
        if (r < n)
        {
            if (minl && a[i] > a[r])
                return false;
            if (!minl && a[i] < a[r])
                return false;
        }
    }
    return true;
}

bool minmax_heap_delete_max(int *a, size_t *n)
{
    if (!n || *n == 0)
        return false;
    if (*n == 1)
    {
        *n = 0;
        return true;
    }

    size_t max_idx = 1;
    if (*n > 2 && a[2] > a[1])
        max_idx = 2;
    a[max_idx] = a[*n - 1];
    (*n)--;

    size_t i = max_idx;
    while (1)
    {
        size_t best = i;
        size_t l = 2 * i + 1, r = 2 * i + 2;
        if (l < *n && a[l] > a[best])
            best = l;
        if (r < *n && a[r] > a[best])
            best = r;

        for (size_t c = 0; c < 4; c++)
        {
            size_t gc = 4 * i + 3 + c;
            if (gc < *n && a[gc] > a[best])
                best = gc;
        }

        if (best == i)
            break;
        int t = a[i];
        a[i] = a[best];
        a[best] = t;
        i = best;
    }

    return true;
}

bool is_strictly_ternary(const GNode *root)
{
    if (!root)
        return true;
    int c = 0;
    for (const GNode *it = root->first_child; it; it = it->next_sibling)
        c++;
    if (c != 0 && c != 3)
        return false;
    for (const GNode *it = root->first_child; it; it = it->next_sibling)
    {
        if (!is_strictly_ternary(it))
            return false;
    }
    return true;
}

static double quad_black_area(const QuadNode *root, int k)
{
    if (!root)
        return 0.0;
    double area = (double)(1u << (2 * k));
    if (root->color == PIXEL_BLACK)
        return area;
    if (root->color == PIXEL_WHITE)
        return 0.0;
    double sum = 0.0;
    for (int i = 0; i < 4; i++)
        sum += quad_black_area(root->child[i], k - 1);
    return sum;
}

double quadtree_black_ratio(const QuadNode *root, int k)
{
    if (k < 0)
        return 0.0;
    double total = (double)(1u << (2 * k));
    if (total == 0.0)
        return 0.0;
    return quad_black_area(root, k) / total;
}

void quadtree_free(QuadNode *root)
{
    if (!root)
        return;
    for (int i = 0; i < 4; i++)
        quadtree_free(root->child[i]);
    free(root);
}

/* =========================
 * Grafos: base
 * ========================= */
GraphM graphm_create(size_t n)
{
    GraphM g;
    g.n = n;
    g.w = (double *)xcalloc(n * n, sizeof(double));
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            g.w[i * n + j] = (i == j) ? 0.0 : AED_INF;
        }
    }
    return g;
}

void graphm_free(GraphM *g)
{
    if (!g)
        return;
    free(g->w);
    g->w = NULL;
    g->n = 0;
}

void graphm_set(GraphM *g, size_t i, size_t j, double c)
{
    g->w[i * g->n + j] = c;
}

double graphm_get(const GraphM *g, size_t i, size_t j)
{
    return g->w[i * g->n + j];
}

GraphL graphl_create(size_t n)
{
    GraphL g;
    g.n = n;
    g.adj = (EdgeNode **)xcalloc(n, sizeof(EdgeNode *));
    return g;
}

void graphl_add_edge(GraphL *g, int u, int v, double w)
{
    EdgeNode *e = (EdgeNode *)xcalloc(1, sizeof(EdgeNode));
    e->to = v;
    e->w = w;
    e->next = g->adj[u];
    g->adj[u] = e;
}

void graphl_free(GraphL *g)
{
    if (!g)
        return;
    for (size_t i = 0; i < g->n; i++)
    {
        EdgeNode *e = g->adj[i];
        while (e)
        {
            EdgeNode *n = e->next;
            free(e);
            e = n;
        }
    }
    free(g->adj);
    g->adj = NULL;
    g->n = 0;
}

DijkstraResult dijkstra_matrix(const GraphM *g, int src)
{
    size_t n = g->n;
    DijkstraResult r;
    r.dist = (double *)xcalloc(n, sizeof(double));
    r.pred = (int *)xcalloc(n, sizeof(int));
    bool *vis = (bool *)xcalloc(n, sizeof(bool));

    for (size_t i = 0; i < n; i++)
    {
        r.dist[i] = AED_INF;
        r.pred[i] = -1;
    }
    r.dist[src] = 0.0;

    for (size_t it = 0; it < n; it++)
    {
        int u = -1;
        double best = AED_INF;
        for (size_t i = 0; i < n; i++)
        {
            if (!vis[i] && r.dist[i] < best)
            {
                best = r.dist[i];
                u = (int)i;
            }
        }
        if (u < 0)
            break;
        vis[u] = true;

        for (size_t v = 0; v < n; v++)
        {
            double w = graphm_get(g, (size_t)u, v);
            if (w >= AED_INF)
                continue;
            if (r.dist[u] + w < r.dist[v])
            {
                r.dist[v] = r.dist[u] + w;
                r.pred[v] = u;
            }
        }
    }

    free(vis);
    return r;
}

DijkstraResult dijkstra_inverse_matrix(const GraphM *g, int dst)
{
    GraphM gt = graphm_create(g->n);
    for (size_t i = 0; i < g->n; i++)
    {
        for (size_t j = 0; j < g->n; j++)
        {
            graphm_set(&gt, i, j, graphm_get(g, j, i));
        }
    }
    DijkstraResult r = dijkstra_matrix(&gt, dst);
    graphm_free(&gt);
    return r;
}

DijkstraResult dijkstra_list(const GraphL *g, int src)
{
    size_t n = g->n;
    DijkstraResult r;
    r.dist = (double *)xcalloc(n, sizeof(double));
    r.pred = (int *)xcalloc(n, sizeof(int));
    bool *vis = (bool *)xcalloc(n, sizeof(bool));

    for (size_t i = 0; i < n; i++)
    {
        r.dist[i] = AED_INF;
        r.pred[i] = -1;
    }
    r.dist[src] = 0.0;

    for (size_t it = 0; it < n; it++)
    {
        int u = -1;
        double best = AED_INF;
        for (size_t i = 0; i < n; i++)
        {
            if (!vis[i] && r.dist[i] < best)
            {
                best = r.dist[i];
                u = (int)i;
            }
        }
        if (u < 0)
            break;
        vis[u] = true;

        for (EdgeNode *e = g->adj[u]; e; e = e->next)
        {
            if (r.dist[u] + e->w < r.dist[e->to])
            {
                r.dist[e->to] = r.dist[u] + e->w;
                r.pred[e->to] = u;
            }
        }
    }

    free(vis);
    return r;
}

void dijkstra_result_free(DijkstraResult *r)
{
    if (!r)
        return;
    free(r->dist);
    free(r->pred);
    r->dist = NULL;
    r->pred = NULL;
}

static bool dfs_cycle(const GraphM *g, int u, int *state)
{
    state[u] = 1;
    for (size_t v = 0; v < g->n; v++)
    {
        if (graphm_get(g, (size_t)u, v) >= AED_INF || (int)v == u)
            continue;
        if (state[v] == 1)
            return true;
        if (state[v] == 0 && dfs_cycle(g, (int)v, state))
            return true;
    }
    state[u] = 2;
    return false;
}

bool graph_is_acyclic_directed(const GraphM *g)
{
    int *state = (int *)xcalloc(g->n, sizeof(int));
    bool cyc = false;
    for (size_t i = 0; i < g->n; i++)
    {
        if (state[i] == 0 && dfs_cycle(g, (int)i, state))
        {
            cyc = true;
            break;
        }
    }
    free(state);
    return !cyc;
}

void floyd_matrix(const GraphM *g, double *dist_out)
{
    size_t n = g->n;
    for (size_t i = 0; i < n * n; i++)
        dist_out[i] = g->w[i];
    for (size_t k = 0; k < n; k++)
    {
        for (size_t i = 0; i < n; i++)
        {
            for (size_t j = 0; j < n; j++)
            {
                double ik = dist_out[i * n + k];
                double kj = dist_out[k * n + j];
                if (ik + kj < dist_out[i * n + j])
                    dist_out[i * n + j] = ik + kj;
            }
        }
    }
}

PathAnswer graph_pseudocenter(const GraphM *g)
{
    PathAnswer ans;
    ans.cost = AED_INF;
    ans.origin = -1;
    ans.dest = -1;

    for (size_t v = 0; v < g->n; v++)
    {
        DijkstraResult d = dijkstra_matrix(g, (int)v);
        double m1 = -1.0, m2 = -1.0;
        int i1 = -1, i2 = -1;
        for (size_t i = 0; i < g->n; i++)
        {
            double x = d.dist[i];
            if (x >= AED_INF)
                continue;
            if (x > m1)
            {
                m2 = m1;
                i2 = i1;
                m1 = x;
                i1 = (int)i;
            }
            else if (x > m2)
            {
                m2 = x;
                i2 = (int)i;
            }
        }
        double sum = (m1 < 0 ? AED_INF : m1 + (m2 < 0 ? 0 : m2));
        if (sum < ans.cost)
        {
            ans.cost = sum;
            ans.origin = (int)v;
            ans.dest = i2;
        }
        dijkstra_result_free(&d);
    }

    return ans;
}

PathAnswer max_cost_trip_dag(const GraphM *g)
{
    PathAnswer out;
    out.cost = -AED_INF;
    out.origin = -1;
    out.dest = -1;

    if (!graph_is_acyclic_directed(g))
        return out;

    size_t n = g->n;
    int *indeg = (int *)xcalloc(n, sizeof(int));
    for (size_t u = 0; u < n; u++)
    {
        for (size_t v = 0; v < n; v++)
        {
            if (u != v && graphm_get(g, u, v) < AED_INF)
                indeg[v]++;
        }
    }

    int *q = (int *)xcalloc(n, sizeof(int));
    size_t head = 0, tail = 0;
    for (size_t i = 0; i < n; i++)
        if (indeg[i] == 0)
            q[tail++] = (int)i;

    int *topo = (int *)xcalloc(n, sizeof(int));
    size_t t = 0;
    while (head < tail)
    {
        int u = q[head++];
        topo[t++] = u;
        for (size_t v = 0; v < n; v++)
        {
            if (graphm_get(g, (size_t)u, v) < AED_INF && --indeg[v] == 0)
                q[tail++] = (int)v;
        }
    }

    for (size_t s = 0; s < n; s++)
    {
        double *dp = (double *)xcalloc(n, sizeof(double));
        for (size_t i = 0; i < n; i++)
            dp[i] = -AED_INF;
        dp[s] = 0.0;

        for (size_t i = 0; i < t; i++)
        {
            int u = topo[i];
            if (dp[u] <= -AED_INF / 2)
                continue;
            for (size_t v = 0; v < n; v++)
            {
                double w = graphm_get(g, (size_t)u, v);
                if (w >= AED_INF)
                    continue;
                if (dp[u] + w > dp[v])
                    dp[v] = dp[u] + w;
            }
        }

        for (size_t v = 0; v < n; v++)
        {
            if (dp[v] > out.cost)
            {
                out.cost = dp[v];
                out.origin = (int)s;
                out.dest = (int)v;
            }
        }

        free(dp);
    }

    free(indeg);
    free(q);
    free(topo);
    return out;
}

bool labyrinth_shortest_path(int n, const bool *blocked, Coord start, Coord end, int *distance_out)
{
    if (n <= 0)
        return false;
    int total = n * n;
    int *dist = (int *)xcalloc((size_t)total, sizeof(int));
    int *q = (int *)xcalloc((size_t)total, sizeof(int));
    for (int i = 0; i < total; i++)
        dist[i] = -1;

    int s = start.r * n + start.c;
    int t = end.r * n + end.c;
    if (s < 0 || s >= total || t < 0 || t >= total || blocked[s] || blocked[t])
    {
        free(dist);
        free(q);
        return false;
    }

    int head = 0, tail = 0;
    q[tail++] = s;
    dist[s] = 0;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (head < tail)
    {
        int u = q[head++];
        if (u == t)
            break;
        int r = u / n, c = u % n;
        for (int k = 0; k < 4; k++)
        {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= n || nc < 0 || nc >= n)
                continue;
            int v = nr * n + nc;
            if (blocked[v] || dist[v] != -1)
                continue;
            dist[v] = dist[u] + 1;
            q[tail++] = v;
        }
    }

    bool ok = dist[t] != -1;
    if (ok && distance_out)
        *distance_out = dist[t];
    free(dist);
    free(q);
    return ok;
}

double distribution_total_min_cost(const GraphM *g, int warehouse, const double *demand)
{
    DijkstraResult d = dijkstra_matrix(g, warehouse);
    double total = 0.0;
    for (size_t i = 0; i < g->n; i++)
    {
        if (d.dist[i] >= AED_INF)
            continue;
        total += d.dist[i] * demand[i];
    }
    dijkstra_result_free(&d);
    return total;
}

double cement_distribution_cost(const GraphM *g, int capital, const double *demand, double truck_unit_cost)
{
    double base = distribution_total_min_cost(g, capital, demand);
    return base * truck_unit_cost;
}

double best_mixed_trip(const GraphM *road, const GraphM *rail, const GraphM *air, int src, int dst)
{
    DijkstraResult d1 = dijkstra_matrix(road, src);
    DijkstraResult d2 = dijkstra_matrix(rail, src);
    DijkstraResult d3 = dijkstra_matrix(air, src);
    double ans = d1.dist[dst];
    if (d2.dist[dst] < ans)
        ans = d2.dist[dst];
    if (d3.dist[dst] < ans)
        ans = d3.dist[dst];
    dijkstra_result_free(&d1);
    dijkstra_result_free(&d2);
    dijkstra_result_free(&d3);
    return ans;
}

double best_two_mode_trip_one_transfer(const GraphM *train, const GraphM *bus, int src, int dst)
{
    size_t n = train->n;
    DijkstraResult t_src = dijkstra_matrix(train, src);
    DijkstraResult b_src = dijkstra_matrix(bus, src);
    double ans = t_src.dist[dst];
    if (b_src.dist[dst] < ans)
        ans = b_src.dist[dst];

    for (size_t k = 0; k < n; k++)
    {
        DijkstraResult t_k = dijkstra_matrix(train, (int)k);
        DijkstraResult b_k = dijkstra_matrix(bus, (int)k);
        double c1 = t_src.dist[k] + b_k.dist[dst];
        double c2 = b_src.dist[k] + t_k.dist[dst];
        if (c1 < ans)
            ans = c1;
        if (c2 < ans)
            ans = c2;
        dijkstra_result_free(&t_k);
        dijkstra_result_free(&b_k);
    }

    dijkstra_result_free(&t_src);
    dijkstra_result_free(&b_src);
    return ans;
}

double best_two_mode_trip_unlimited(const GraphM *a, const GraphM *b, int src, int dst)
{
    GraphM g = graphm_create(a->n * 2);
    size_t n = a->n;
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            graphm_set(&g, i, j, graphm_get(a, i, j));
            graphm_set(&g, i + n, j + n, graphm_get(b, i, j));
        }
        graphm_set(&g, i, i + n, 0.0);
        graphm_set(&g, i + n, i, 0.0);
    }
    DijkstraResult d = dijkstra_matrix(&g, src);
    double ans = d.dist[dst];
    if (d.dist[dst + (int)n] < ans)
        ans = d.dist[dst + (int)n];
    dijkstra_result_free(&d);
    graphm_free(&g);
    return ans;
}

double best_two_mode_with_taxi(const GraphM *a, const GraphM *b, int src, int dst, double taxi_cost)
{
    GraphM g = graphm_create(a->n * 2);
    size_t n = a->n;
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            graphm_set(&g, i, j, graphm_get(a, i, j));
            graphm_set(&g, i + n, j + n, graphm_get(b, i, j));
        }
        graphm_set(&g, i, i + n, taxi_cost);
        graphm_set(&g, i + n, i, taxi_cost);
    }
    DijkstraResult d = dijkstra_matrix(&g, src);
    double ans = d.dist[dst];
    if (d.dist[dst + (int)n] < ans)
        ans = d.dist[dst + (int)n];
    dijkstra_result_free(&d);
    graphm_free(&g);
    return ans;
}

double best_three_mode_with_taxi(const GraphM *a, const GraphM *b, const GraphM *c, int src, int dst, double taxi_cost)
{
    size_t n = a->n;
    GraphM g = graphm_create(n * 3);
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            graphm_set(&g, i, j, graphm_get(a, i, j));
            graphm_set(&g, i + n, j + n, graphm_get(b, i, j));
            graphm_set(&g, i + 2 * n, j + 2 * n, graphm_get(c, i, j));
        }
        graphm_set(&g, i, i + n, taxi_cost);
        graphm_set(&g, i + n, i, taxi_cost);
        graphm_set(&g, i, i + 2 * n, taxi_cost);
        graphm_set(&g, i + 2 * n, i, taxi_cost);
        graphm_set(&g, i + n, i + 2 * n, taxi_cost);
        graphm_set(&g, i + 2 * n, i + n, taxi_cost);
    }

    DijkstraResult d = dijkstra_matrix(&g, src);
    double ans = d.dist[dst];
    if (d.dist[dst + (int)n] < ans)
        ans = d.dist[dst + (int)n];
    if (d.dist[dst + (int)(2 * n)] < ans)
        ans = d.dist[dst + (int)(2 * n)];

    dijkstra_result_free(&d);
    graphm_free(&g);
    return ans;
}

static GraphM merge_islands(const GraphM *islands, size_t count, const Bridge *bridges, size_t bcount)
{
    size_t total = 0;
    for (size_t i = 0; i < count; i++)
        total += islands[i].n;
    GraphM g = graphm_create(total);

    size_t base = 0;
    for (size_t id = 0; id < count; id++)
    {
        for (size_t i = 0; i < islands[id].n; i++)
        {
            for (size_t j = 0; j < islands[id].n; j++)
            {
                graphm_set(&g, base + i, base + j, graphm_get(&islands[id], i, j));
            }
        }
        base += islands[id].n;
    }

    size_t *offset = (size_t *)xcalloc(count, sizeof(size_t));
    for (size_t i = 1; i < count; i++)
        offset[i] = offset[i - 1] + islands[i - 1].n;

    for (size_t i = 0; i < bcount; i++)
    {
        size_t u = offset[bridges[i].island_a] + (size_t)bridges[i].city_a;
        size_t v = offset[bridges[i].island_b] + (size_t)bridges[i].city_b;
        graphm_set(&g, u, v, 0.0);
        graphm_set(&g, v, u, 0.0);
    }

    free(offset);
    return g;
}

double archipelago_cost_with_bridges(const GraphM *islands, size_t islands_count, const Bridge *bridges, size_t bridge_count)
{
    GraphM g = merge_islands(islands, islands_count, bridges, bridge_count);
    size_t total = g.n;
    double *dist = (double *)xcalloc(total * total, sizeof(double));
    floyd_matrix(&g, dist);
    double sum = 0.0;
    for (size_t i = 0; i < total; i++)
    {
        for (size_t j = 0; j < total; j++)
        {
            if (dist[i * total + j] < AED_INF)
                sum += dist[i * total + j];
        }
    }
    free(dist);
    graphm_free(&g);
    return sum;
}

Bridge best_single_bridge_two_islands(const GraphM *fobos, const GraphM *deimos, const int *coastal_f, size_t nf, const int *coastal_d, size_t nd)
{
    Bridge best = {0, 0, 1, 0};
    double best_cost = AED_INF;

    GraphM islands[2] = {*fobos, *deimos};
    for (size_t i = 0; i < nf; i++)
    {
        for (size_t j = 0; j < nd; j++)
        {
            Bridge b = {0, coastal_f[i], 1, coastal_d[j]};
            double c = archipelago_cost_with_bridges(islands, 2, &b, 1);
            if (c < best_cost)
            {
                best_cost = c;
                best = b;
            }
        }
    }

    return best;
}

double best_two_bridges_three_islands(const GraphM *i1, const GraphM *i2, const GraphM *i3,
                                      const int *c1, size_t nc1, const int *c2, size_t nc2,
                                      const int *c3, size_t nc3,
                                      Bridge *out_b1, Bridge *out_b2)
{
    GraphM islands[3] = {*i1, *i2, *i3};
    double best = AED_INF;

    for (size_t a = 0; a < nc1; a++)
    {
        for (size_t b = 0; b < nc2; b++)
        {
            for (size_t c = 0; c < nc3; c++)
            {
                Bridge cand[2];
                cand[0] = (Bridge){0, c1[a], 1, c2[b]};
                cand[1] = (Bridge){1, c2[b], 2, c3[c]};
                double cost = archipelago_cost_with_bridges(islands, 3, cand, 2);
                if (cost < best)
                {
                    best = cost;
                    if (out_b1)
                        *out_b1 = cand[0];
                    if (out_b2)
                        *out_b2 = cand[1];
                }

                cand[0] = (Bridge){0, c1[a], 2, c3[c]};
                cand[1] = (Bridge){2, c3[c], 1, c2[b]};
                cost = archipelago_cost_with_bridges(islands, 3, cand, 2);
                if (cost < best)
                {
                    best = cost;
                    if (out_b1)
                        *out_b1 = cand[0];
                    if (out_b2)
                        *out_b2 = cand[1];
                }
            }
        }
    }

    return best;
}
