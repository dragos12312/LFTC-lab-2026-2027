/* t_runtime.txt translated to C */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    long long *data;
    long long size;
} Squad;

static void runtime_error(const char *msg) {
    fprintf(stderr, "runtime error: %s\n", msg);
    exit(1);
}

/* GANG ... SCATTER */
static Squad squad_make(long long size, const long long *values) {
    Squad s;
    s.size = size;
    s.data = malloc((size > 0 ? size : 1) * sizeof(long long));
    if (s.data == NULL) runtime_error("out of memory");
    if (size > 0) memcpy(s.data, values, size * sizeof(long long));
    return s;
}

/* squad AT index */
static long long *squad_at(Squad *s, long long index) {
    if (index < 0 || index >= s->size) runtime_error("index out of range");
    return &s->data[index];
}

static long long dsl_div(long long a, long long b) {
    if (b == 0) runtime_error("division by zero");
    return a / b;
}

static long long dsl_mod(long long a, long long b) {
    if (b == 0) runtime_error("division by zero");
    return a % b;
}

static long long read_number(void) {
    long long v;
    if (scanf("%lld", &v) != 1) runtime_error("expected a number");
    return v;
}

int main(void) {
    long long a = 0;
    long long b = 0;
    Squad sq = {NULL, 0};

    a = read_number();
    b = read_number();
    sq = squad_make(3, (long long[]){10, 20, 30});
    printf("start\n");
    printf("a split b: %lld\n", dsl_div(a, b));
    printf("a bonus b: %lld\n", dsl_mod(a, b));
    printf("sq at a: %lld\n", *squad_at(&sq, a));
    *squad_at(&sq, b) = 99;
    printf("sq at b: %lld\n", *squad_at(&sq, b));
    printf("done\n");

    free(sq.data);
    return 0;
}
