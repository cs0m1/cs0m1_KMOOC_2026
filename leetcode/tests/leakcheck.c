/* A tesztek -Wl,--wrap=... kapcsolóval fordulnak: minden malloc/calloc/realloc/free ide fut be. */
#include <stdlib.h>
void *__real_malloc(size_t); void *__real_calloc(size_t, size_t);
void *__real_realloc(void *, size_t); void __real_free(void *);
static int live = 0;
int liveAllocations(void) { return live; }
void *__wrap_malloc(size_t n) { void *p = __real_malloc(n); if (p) live++; return p; }
void *__wrap_calloc(size_t n, size_t s) { void *p = __real_calloc(n, s); if (p) live++; return p; }
void *__wrap_realloc(void *old, size_t n) { void *p = __real_realloc(old, n); if (p && !old) live++; return p; }
void __wrap_free(void *p) { if (p) live--; __real_free(p); }
