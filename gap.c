#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>

#define TODO() assert(0 && "Not implemented yet.")
#define UNUSED(x) (void)x

#define GAP_INITIAL_SIZE 16
#define DATA_INITIAL_SIZE 128

#define GAP_VERSION 1 /* Increment when struct is changed! */
typedef struct {
    uint32_t gap_start;
    uint32_t gap_end;
    uint32_t data_end;
    uint32_t allocated;
    char *data;
} Gap;

#if (GAP_VERSION != 1)
#error "gap_init: function update required"
#endif
int gap_init(Gap *g)
{
    assert(g != NULL);
    assert(g->data_end == 0);
    assert(g->allocated == 0);
    assert(g->gap_start == 0);
    assert(g->gap_end == 0);
    assert(g->data == NULL);

    g->gap_start = 0;
    g->gap_end = GAP_INITIAL_SIZE;
    g->data_end = GAP_INITIAL_SIZE;
    g->allocated = DATA_INITIAL_SIZE;

    g->data = malloc(sizeof(*g->data) * g->allocated);
    assert(g->data);

    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);
    return 0;
}

#if (GAP_VERSION != 1)
#error "gap_uninit: function update required"
#endif
int gap_uninit(Gap *g)
{
    assert(g != NULL);
    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    free(g->data);

    g->gap_start = 0;
    g->gap_end = 0;
    g->data_end = 0;
    g->allocated = 0;
    g->data = NULL;

    return 0;
}

#if (GAP_VERSION != 1)
#error "gap_print: function update required"
#endif
int gap_print(Gap *g)
{
    assert(g != NULL);
    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    write(STDOUT_FILENO, &g->data[0], g->gap_start);
    write(STDOUT_FILENO, &g->data[g->gap_end], g->data_end - g->gap_end);

    return 0;
}

#if (GAP_VERSION != 1)
#error "gap_insert: function update required"
#endif
int gap_insert(Gap *g, char c)
{
    assert(g != NULL);
    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    assert(c >= 0);

    if (g->gap_start == g->gap_end) {
        g->gap_end += GAP_INITIAL_SIZE;
        g->data_end += GAP_INITIAL_SIZE;

        if (g->data_end > g->allocated) {
            while (g->data_end > g->allocated) g->allocated *= 2;
            g->data = realloc(g->data, g->allocated);
            assert(g->data != NULL);
        }

        memmove(
            &g->data[g->gap_end],
            &g->data[g->gap_start],
            g->data_end - g->gap_start
        );
    }

    g->data[g->gap_start] = c;
    g->gap_start += 1;

    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    return 0;
}

#if (GAP_VERSION != 1)
#error "gap_move: function update required"
#endif
int gap_move(Gap *g, uint32_t to)
{
    uint32_t gap_len;

    assert(g != NULL);
    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    assert(to <= g->data_end);

    gap_len = g->gap_end - g->gap_start;

    if (to > g->gap_start) {
        memmove(
            &g->data[g->gap_start],
            &g->data[g->gap_end],
            to - g->gap_start
        );
    } else if (to < g->gap_start) {
        memmove(
            &g->data[to + gap_len],
            &g->data[to],
            g->gap_start - to
        );
    }

    g->gap_start = to;
    g->gap_end = to + gap_len;

    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    return 0;
}

#if (GAP_VERSION != 1)
#error "gap_insert_cstr: function update required"
#endif
int gap_insert_cstr(Gap *g, const char *str)
{
    uint32_t len = strlen(str);

    assert(g != NULL);
    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    assert(str != NULL);

    for (uint32_t i = 0; i < len; i++)
        gap_insert(g, str[i]);

    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    return 0;
}

#if (GAP_VERSION != 1)
#error "gap_backspace: function update required"
#endif
int gap_backspace(Gap *g, uint32_t n)
{
    assert(g != NULL);
    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    if (n <= g->gap_start)
        g->gap_start -= n;
    else
        g->gap_start = 0;

    assert(g->gap_start <= g->gap_end);
    assert(g->data_end >= g->gap_end);
    assert(g->allocated != 0);
    assert(g->allocated >= g->data_end);
    assert(g->data != NULL);

    return 0;
}

int main(void)
{
    Gap g = {0};

    gap_init(&g);

    gap_insert_cstr(&g, "Hello, world!\n");
    gap_print(&g);
    gap_move(&g, 6);
    gap_insert_cstr(&g, " beautiful");
    gap_print(&g);
    gap_backspace(&g, 100);
    gap_print(&g);
    gap_insert_cstr(&g, "Hi");
    gap_print(&g);

    gap_uninit(&g);

    return 0;
}
