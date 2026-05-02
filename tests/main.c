#include "aed.h"

#include <stdio.h>
#include <stdlib.h>

static BNode *bnode(int v, BNode *p)
{
    BNode *n = (BNode *)calloc(1, sizeof(BNode));
    n->value = v;
    n->parent = p;
    return n;
}

static void test_practica1(void)
{
    BNode *r = bnode(10, NULL);
    r->left = bnode(5, r);
    r->right = bnode(12, r);
    r->left->left = bnode(3, r->left);
    r->left->right = bnode(7, r->left);

    printf("P1 nodos=%zu altura=%d desequilibrio=%d pseudocompleto=%d\n",
           abin_count_nodes(r), abin_height(r), abin_imbalance_level(r), abin_is_pseudocomplete(r));

    BNode *m = abin_mirror_copy(r, NULL);
    printf("P1 similar(r,mirror)=%d\n", abin_are_similar(r, m));

    AbinArray arr = abin_to_inorder_array(r);
    printf("P1 vector_inorden_tam=%zu\n", arr.size);

    abin_array_free(&arr);
    abin_free(r);
    abin_free(m);
}

static void test_practica2_3(void)
{
    GraphM g = graphm_create(5);
    graphm_set(&g, 0, 1, 2.0);
    graphm_set(&g, 1, 2, 4.0);
    graphm_set(&g, 0, 3, 1.0);
    graphm_set(&g, 3, 2, 2.0);
    graphm_set(&g, 2, 4, 3.0);

    DijkstraResult d = dijkstra_matrix(&g, 0);
    printf("P2 dijkstra 0->4=%.2f\n", d.dist[4]);
    dijkstra_result_free(&d);

    PathAnswer pc = graph_pseudocenter(&g);
    printf("P2 pseudocentro=%d diametro_aprox=%.2f\n", pc.origin, pc.cost);

    bool ac = graph_is_acyclic_directed(&g);
    printf("P2 aciclico=%d\n", ac);

    PathAnswer longest = max_cost_trip_dag(&g);
    printf("P3 viaje_mas_caro_dag origen=%d destino=%d coste=%.2f\n",
           longest.origin, longest.dest, longest.cost);

    bool blocked[9] = {false, false, false, true, true, false, false, false, false};
    Coord s = {0, 0};
    Coord t = {2, 2};
    int dist = -1;
    bool ok = labyrinth_shortest_path(3, blocked, s, t, &dist);
    printf("P3 laberinto_ok=%d dist=%d\n", ok, dist);

    graphm_free(&g);
}

static void test_practica4(void)
{
    BSTNode *a = NULL;
    BSTNode *b = NULL;
    int av[] = {7, 5, 12, 9, 17, 8, 11, 10};
    int bv[] = {4, 5, 8, 14, 17};

    for (size_t i = 0; i < sizeof(av) / sizeof(av[0]); i++)
        bst_insert(&a, av[i]);
    for (size_t i = 0; i < sizeof(bv) / sizeof(bv[0]); i++)
        bst_insert(&b, bv[i]);

    bst_delete_subtree(&a, 9);
    bst_balance(&a);

    BSTNode *u = bst_union_balanced(a, b);
    BSTNode *in = bst_intersection_balanced(a, b);
    BSTNode *d = bst_diamond_balanced(a, b);

    printf("P4 union_contiene_14=%d inter_contiene_5=%d diamond_contiene_14=%d\n",
           bst_contains(u, 14), bst_contains(in, 5), bst_contains(d, 14));

    IntHeap h;
    minheap_init(&h);
    minheap_push(&h, 8);
    minheap_push(&h, 3);
    minheap_push(&h, 12);
    minheap_push(&h, 1);
    minheap_remove_value(&h, 3);
    printf("P4 minheap_size=%zu\n", h.size);

    minheap_free(&h);
    bst_free(a);
    bst_free(b);
    bst_free(u);
    bst_free(in);
    bst_free(d);
}

int main(void)
{
    test_practica1();
    test_practica2_3();
    test_practica4();
    puts("OK");
    return 0;
}
