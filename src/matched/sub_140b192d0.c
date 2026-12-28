#include <string.h>
extern "C" char g_141169600, g_141169668;
struct Base {
    void *volatile table;
    __forceinline Base() { table = &g_141169600; }
    ~Base();
};
struct sub_140b192d0 : Base {
    void *data;
    int size, block;
    void *next;
    sub_140b192d0(void *p, int n, int b);
};
sub_140b192d0::sub_140b192d0(void *p, int n, int b) {
    table = &g_141169668;
    data = p;
    size = n;
    block = b > 0 ? b : n;
    memset(&next, 0, 8);
}
