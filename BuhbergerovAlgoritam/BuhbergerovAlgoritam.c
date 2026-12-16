#include <stdio.h>
#include <igraph/igraph.h>

int main(int argc, char** argv) {
    const char* path = "./input.graphml";

    igraph_set_attribute_table(&igraph_cattribute_table);

    FILE* f = fopen(path, "r");
    if (!f) {
        perror("fopen");
        return 1;
    }

    igraph_t g;
    igraph_error_t err = igraph_read_graph_graphml(&g, f, 0);
    fclose(f);
    if (err != IGRAPH_SUCCESS) {
        fprintf(stderr, "Greska pri citanju GraphML: %s\n", igraph_strerror(err));
        return 1;
    }

    igraph_integer_t n = igraph_vcount(&g);
    igraph_integer_t m = igraph_ecount(&g);
    printf("Cvorova: %lld, grana: %lld, usmeren: %s\n",
        (long long)n, (long long)m, igraph_is_directed(&g) ? "da" : "ne");

    printf("\nCvorovi:\n");
    for (igraph_integer_t i = 0; i < n; i++) {
        if (igraph_cattribute_has_attr(&g, IGRAPH_ATTRIBUTE_VERTEX, "label")) {
            printf("  %lld: label=%s\n", (long long)i,
                igraph_cattribute_VAS(&g, "label", i));
        }
        else {
            printf("  %lld\n", (long long)i);
        }
    }

    printf("\nGrane:\n");
    for (igraph_integer_t e = 0; e < m; e++) {
        igraph_integer_t from, to;
        igraph_edge(&g, e, &from, &to);
        printf("  %lld: %lld -- %lld", (long long)e, (long long)from, (long long)to);
        if (igraph_cattribute_has_attr(&g, IGRAPH_ATTRIBUTE_EDGE, "weight")) {
            printf("  (weight=%g)", igraph_cattribute_EAN(&g, "weight", e));
        }
        printf("\n");
    }

    igraph_destroy(&g);
    return 0;
}