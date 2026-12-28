#include <string.h>
extern "C" char g_1411695d0, g_141169638;
struct Base {
    void *volatile table;
    __forceinline Base() { table = &g_1411695d0; }
    ~Base();
};
struct sub_140b19290 : Base {
    void *data;
    int size, block;
    void *next;
    sub_140b19290(void *p, int n, int b);
};
sub_140b19290::sub_140b19290(void *p, int n, int b) {
    table = &g_141169638;
    data = p;
    size = n;
    block = b > 0 ? b : n;
    memset(&next, 0, 8);
}
