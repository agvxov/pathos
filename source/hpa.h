#define NAME(x) x ## _clustered

#include "a_star.inc"

#define AT(a, s)  a[s.y * width + s.x]

typedef struct {
    spacial_t a;
    spacial_t b;
    int distance;
} edge_t;

kvec_t(edge_t) edges;
spacial_vector touched;

static inline
void add_edge(edge_t e) {
    kv_push(edge_t, edges, e);
}

//bool my_is_blank(const int i, [[maybe_unused]] void * d) {
//    return !OFF(map, i);
//}

void build_inner_edges(int * map, cluster_t * c) {
    spacial_vector points = c->e;
    for (size_t i = 0; i < kv_size(points); i++) {
        for (size_t h = i; h < kv_size(points); h++) {
            if (i == h) { continue; }
            spacial_t a = kv_A(points, i);
            spacial_t b = kv_A(points, h);

            // XXX
            //touched = a_star(a, b, my_is_blank, cluster_size*cluster_size);
            spacial_vector v = a_star_clustered(
                a,
                b,
                cluster_size*cluster_size,
                c
            );

            if (kv_size(v) == 0) { continue; }

            kv_append(spacial_t, touched, v);
            add_edge((edge_t) {
                .a = a,
                .b = b,
                .distance = kv_size(v),
            });
        }
    }
}

void build_entrances(int *map, cluster_t * cluster1, cluster_t * cluster2, spacial_t a, spacial_t b, direction_fn d) {
    bool is_within_entrance = false;
    for (int i = 0; i < cluster_size; i++) {
        a = d(a);
        b = d(b);

        bool is_blocked = AT(map, a) || AT(map, b);

        if (is_blocked) {
            is_within_entrance = false;
        } else {
            if (!is_within_entrance) {
                is_within_entrance = true;

                add_edge((edge_t) {
                    .a = a,
                    .b = b,
                    .distance = 1,
                });

                kv_push(spacial_t, cluster1->e, a);
                kv_push(spacial_t, cluster2->e, b);
            }
        }
    }
}

void build_clusters(int * map) {
    const int cluster_x_n = width / cluster_size;
    const int cluster_y_n = height / cluster_size;
    const int cluster_n = cluster_x_n * cluster_y_n;

    cluster_t * clusters = malloc(cluster_n * sizeof(cluster_t));
    for (int i = 0; i < cluster_n; i++) {
        cluster_t * c = &OFF(clusters, i);
        kv_init(c->e);
    }

    for (int y = 0; y < cluster_y_n; y++) {
        for (int x = 0; x < cluster_x_n; x++) {
            spacial_vector inner_points;
            kv_init(inner_points);

            spacial_t pos = (spacial_t){
                .x = x,
                .y = y,
            };
            cluster_t * c = &clusters[pos.y * cluster_x_n + pos.x];
            c->pos = pos;

            if (pos.x + 1 < width / cluster_size) {
                spacial_t np = right(pos);
                cluster_t * neighbor = &clusters[np.y * cluster_x_n + np.x];

                spacial_t start = (spacial_t) {
                    .x = pos.x * cluster_size + cluster_size - 1,
                    .y = pos.y * cluster_size - 1,
                };
                spacial_t next  = right(start);

                build_entrances(map, c, neighbor, start, next, down);
            }

            if (pos.y + 1 < height / cluster_size) {
                spacial_t np = down(pos);
                cluster_t * neighbor = &clusters[np.y * cluster_x_n + np.x];

                spacial_t start = (spacial_t) {
                    .x = pos.x * cluster_size - 1,
                    .y = pos.y * cluster_size + cluster_size - 1,
                };
                spacial_t next  = down(start);

                build_entrances(map, c, neighbor, start, next, right);
            }

            if (pos.x - 1 >= 0) {
                spacial_t np = left(pos);
                cluster_t * neighbor = &clusters[np.y * cluster_x_n + np.x];

                spacial_t start = (spacial_t) {
                    .x = pos.x * cluster_size,
                    .y = pos.y * cluster_size - 1,
                };
                spacial_t next  = left(start);

                build_entrances(map, c, neighbor, start, next, down);
            }

            if (pos.y - 1 >= 0) {
                spacial_t np = up(pos);
                cluster_t * neighbor = &clusters[np.y * cluster_x_n + np.x];

                spacial_t start = (spacial_t) {
                    .x = pos.x * cluster_size - 1,
                    .y = pos.y * cluster_size,
                };
                spacial_t next  = up(start);

                build_entrances(map, c, neighbor, start, next, right);
            }
        }
    }

    for (int i = 0; i < cluster_n; i++) {
        cluster_t * c = &OFF(clusters, i);
        build_inner_edges(map, c);
    }
}

void hpa_preprocess(int * map) {
    kv_init(edges);
    kv_init(touched);

    build_clusters(map);
}
