#include <string.h>
extern int sub_140c69500(void *, const char *, size_t, const char *, size_t);
int sub_140c69640(void *p, const char *a, const char *b) {
    return sub_140c69500(p, a, strlen(a), b, strlen(b));
}
