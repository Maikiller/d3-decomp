#include <stdarg.h>
int sub_140c2e190(void *, int, va_list);
int sub_140c30730(void *p, int opt, ...) {
    va_list args;
    if (!p) return 0x2b;
    va_start(args, opt);
    int result = sub_140c2e190(p, opt, args);
    va_end(args);
    return result;
}
