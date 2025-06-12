#include <string.h>
#include <limits.h>
#include <graphviz/cgraph.h>
#include <kvec.h>
#include "list.h"
#include <dictate.h>


typedef enum {
    INNER_EDGE, // INTRA
    OUTER_EDGE, // INTER
} edge_type_t;


typedef struct {
    kvec_t(node_t*)    nodes; // public Dictionary<GridTile, Node> Nodes;
    kvec_t(cluster_t*) lower_clusters;

    int width, height;
} cluster_t;

void cluster_init(void) {
    kvec_init();
}

Agraph_t * abstract_maze(size_t n_tiles) {
    Agraph_t * r = agopen("G", Agunidirected, NULL);

  // -----
    // Abstract maze
    cluster_t clusters[level];
    kvec_t() entrances;
    kv_init(entrances);

    clusters[0] = build_clusters(0);

    // we construct the entraces, for every neighbouring cluster pair
    for (auto c : clusters[0]) {
        for (int i = directions[i] != NULL; i++) {
            spacial_t next = directions[i](c*cluster_size);
            entrances.append(build_enterences(c, next);
        }
    }

    // Build graph
    for (auto e : entrances) {
        c1 = get_cluster1(e, 1);
        c2 = get_cluster2(e, 1);
        n1 = new_node(e, c1);
        n2 = new_node(e, c2);
        add_node(n1, 1);
        add_node(n2, 1);
        add_edge(n1, n2, 1, 1, INTER);
    }
  // -------

    for (int i = 0; i < n_tiles; i++) {
        if (!is_blank(OFF(i))) { continue; }
        nodes.add({ FROM(i), new_node(FROM(i)) });
    }

    return r;
}

/* The cluster size has to be multiple units or the level is useless.
 */
size_t deduce_actual_level(size_t level, size_t scaling_factor) {
    size_t r = level;

    for (int i = 0; i < level; i++) {
        cluster_size *= scaling_factor;

        int w = ceil(map_width / cluster_size);
        int h = ceil(map_height / cluster_size);

        if (w <= 1
        &&  h <= 1) {
            r = i;
            break;
        }
    }

    return r;
}

void preprocessing(size_t cluster_size, size_t level) {
    const int scaling_factor = 3;

    level = deduce_actual_level(level, scaling_factor);

    M = abstract_maze();

    levels[0] = build_clusters(0);
    // XXX repetition
    for (auto c : clusters[0]) {
        // XXX combination?
        for (auto n1, n2 : N[c]) {
            if (n1 == n2) { continue; }

            d = search_for_distance(n1, n2, c);
            if (d < INT_MAX) {
                add_edge(n1, n2, l, d, INTRA);
            }
        }
    }

    // Add levels to graph
    for (int l = 2; l <= level; l++) {
        clusters[l] = build_clusters(l);
        // XXX combination?
        for (int i = 0; i < clusters[l].size(); i++) {
            if (!adjacent(clusters[1][i], C[1][i+1])) { continue; }

            e = get_entrances(clusters[1][i], C[1][i+1]);
            for (int i = 0; i < h.size(); i++) {
                set_level(get_node1(e[i]), l);
                set_level(get_node2(e[i]), l);
                set_level(get_edge(e[i]), l);
            }
        }

        for (auto c : clusters[l]) {
            // XXX combination?
            for (auto n1, n2 : N[c]) {
                if (n1 == n2) { continue; }

                d = search_for_distance(n1, n2, c);
                if (d < INT_MAX) {
                    add_edge(n1, n2, l, d, INTRA);
                }
            }
        }
    }
}

spacial_vector hpa_star(spacial_t start, spacial_t end, boolean_fn is_blank, size_t n_tiles) {

}


signed main(void) {
    return 0;
}
