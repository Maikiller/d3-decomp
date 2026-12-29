#include <setjmp.h>
extern "C" void sub_140ea3570(void *, void *);
extern "C" void *sub_140e9c420(jmp_buf p, void *arg) {
    if (setjmp(p) == 0) sub_140ea3570(p, arg);
    return p;
}
