/*
// h(n) = max(abs(dx), abs(dy)) or D * (dx + dy) + (D2 - 2 * D) * min(dx, dy)


*/

/*
  #define DUMP(a) \
    for (int i = 0; i < map_height*map_width; i++) {     \
        dictate(OFF(a, i), " ");                         \
        if ((i + 1) % map_width == 0) { dictate("\n"); } \
    }

    spacial_vector r = hpa_star(
        (spacial_t) { .x = 0, .y = 0 },
        (spacial_t) { .x = 4, .y = 5 },
        my_is_blank,
        map_width*map_height
    );

    char path[map_width*map_height];
    for (int i = 0; i < map_width*map_height; i++) {
        OFF(path, i) = (OFF(map, i) ? '#' : '0');
    }

    for (int i = 0; i < kv_size(r); i++) {
        AT(path, kv_A(r, i)) = 'x';
    }

    DUMP(path);

    kv_destroy(r);

    return 0;

*/
/*
void abstractMaze(void) {
    E = ∅;
    C[1] = buildClusters(1);
    for (each c1 , c2 ∈ C[1]) {
        if (adjacent(c1 , c2 ))
            E = E ∪ buildEntrances(c1 , c2 );
    }
}


void addLevelToGraph(int l) {
    C[l] = buildClusters(l);
    for (each c1 , c2 ∈ C[l]) {
        if (adjacent(c1 , c2 ) == false)
            continue;
        for (each e ∈ getEntrances(c1 , c2 )) {
            setLevel(getNode1(e), l);
            setLevel(getNode2(e), l);
            setLevel(getEdge(e), l);
        }
    }
    for (each c ∈ C[l])
        for (each n1 , n2 ∈ N [c], n1 6= n2 ) {
            d = searchForDistance(n1 , n2 , c);
            if (d < ∞)
                addEdge(n1 , n2 , l, d, INTRA)
            }
}


void buildGraph(void) {
    for (each e ∈ E) {
        c1 = getCluster1(e, 1);
        c2 = getCluster2(e, 1);
        n1 = newNode(e, c1 );
        n2 = newNode(e, c2 );
        addNode(n1 , 1);
        addNode(n2 , 1);
        addEdge(n1 , n2 , 1, 1, INTER);
    }
    for (each c ∈ C[1]) {
        for (each n1 , n2 ∈ N [c], n1 6= n2 ) {
            d = searchForDistance(n1 , n2 , c);
            if (d < ∞)
                addEdge(n1 , n2 , 1, d, INTRA);
        }
    }
}

void preprocessing(int maxLevel) {
    abstractMaze();
    buildGraph();
    for (l = 2; l ≤ maxLevel; l + +)
        addLevelToGraph(l);
}
*/

//void build_entraces(int * map) {
//    /* > An entrance e is a set of tiles that
//     * >  respects the following (4) conditions:
//     */
//
//    /* > 1) The border limitation condition: e ⊂ l1 ∪ l2.
//     * >     This condition states that an entrance is defined along
//     * >     and cannot exceed the border between two adjacent clusters.
//     */
//    /* > 2) The symmetry condition: ∀t ∈ l1 ∪ l2 : t ∈ e ⇔ symm(t) ∈ e.
//     */
//    /* > 3) The obstacle free condition: an entrance contains no obstacle tiles.
//     */
//    /* > 4) The maximality condition: an entrance is extended in both
//     * >     directions as long as the previous conditions remain true.
//     */
//
//     // XXX: you are not using cluster2, nigger
//
//    for (int i = 0; i < (height/cluster_size); i++) {
//        for (int h = 0; h < (width/cluster_size-1); h++) {
//            spacial_t cluster1 = (spacial_t) { .x = h,     .y = i, };
//            spacial_t cluster2 = (spacial_t) { .x = h + 1, .y = i, };
//
//            //int edge_y = (cluster1.y * cluster_size) + cluster_size;
//            int edge_x = (cluster1.x * cluster_size) + cluster_size - 1;
//            int start_y = cluster1.y * cluster_size;
//
//            bool is_within_entrance = false;
//            for (int i = 0; i < cluster_size; i++) {
//                spacial_t a = (spacial_t) { .x = edge_x    , .y = start_y + i};
//                spacial_t b = (spacial_t) { .x = edge_x + 1, .y = start_y + i};
//                bool is_blocked = AT(map, a)
//                               || AT(map, b)
//                ;
//
//                // NOTE: not xor logic, nice
//                if (is_blocked) {
//                    if (is_within_entrance) {
//                        is_within_entrance = false;
//                    }
//                } else {
//                    if (!is_within_entrance) {
//                        is_within_entrance = true;
//                        kv_push(edge_t, edges, (edge_t) {
//                            .a = a COMA
//                            .b = b COMA
//                        });
//                    }
//                }
//            }
//
//            /* > For each entrance, we define one or two transitions,
//             * >  depending on the entrance width.
//             */
//            // XXX
//        }
//    }
//
//    for (int i = 0; i < (height/cluster_size)-1; i++) {
//        for (int h = 0; h < (width/cluster_size); h++) {
//            spacial_t cluster1 = (spacial_t) { .x = h, .y = i, };
//            spacial_t cluster2 = (spacial_t) { .x = h, .y = i + 1, };
//
//            //int edge_y = (cluster1.y * cluster_size) + cluster_size;
//            int edge_y = (cluster1.y * cluster_size) + cluster_size - 1;
//            int start_x = cluster1.x * cluster_size;
//
//            bool is_within_entrance = false;
//            for (int i = 0; i < cluster_size; i++) {
//                spacial_t a = (spacial_t) { .x = start_x + i, .y = edge_y    };
//                spacial_t b = (spacial_t) { .x = start_x + i, .y = edge_y + 1};
//                bool is_blocked = AT(map, a)
//                               || AT(map, b)
//                ;
//
//                // NOTE: not xor logic, nice
//                if (is_blocked) {
//                    if (is_within_entrance) {
//                        is_within_entrance = false;
//                    }
//                } else {
//                    if (!is_within_entrance) {
//                        is_within_entrance = true;
//                        kv_push(edge_t, edges, (edge_t) {
//                            .a = a COMA
//                            .b = b COMA
//                        });
//                    }
//                }
//            }
//
//            /* > For each entrance, we define one or two transitions,
//             * >  depending on the entrance width.
//             */
//            // XXX
//        }
//    }
//}

/*

void build_entrances(int *map) {
    int clusters_x = width / cluster_size;
    int clusters_y = height / cluster_size;

    // Horizontal entrances
    for (int y = 0; y < clusters_y; y++) {
        for (int x = 0; x < clusters_x - 1; x++) {
            spacial_t cluster1 = { .x = x,     .y = y };
            spacial_t cluster2 = { .x = x + 1, .y = y };
            process_entrances(map, cluster1, cluster2, true);
        }
    }

    // Vertical entrances
    for (int y = 0; y < clusters_y - 1; y++) {
        for (int x = 0; x < clusters_x; x++) {
            spacial_t cluster1 = { .x = x, .y = y };
            spacial_t cluster2 = { .x = x, .y = y + 1 };
            process_entrances(map, cluster1, cluster2, false);
        }
    }
}
*/
