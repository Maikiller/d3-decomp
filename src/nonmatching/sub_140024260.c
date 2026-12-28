#pragma optimize("", off)
extern void* (*g_query)(unsigned);
extern void (*g_enter)(unsigned, void**);
extern void (*g_leave)(unsigned, void*, int);
extern void* g_real;
extern unsigned char g_init;
typedef int (*F)(void*, void*);
int f(void* a, void* b)
{
    if (g_query && !g_real && !g_init) { g_real = g_query(0x1fb0bc30); g_init = 1; }
    if (!g_real) return -3;
    {
        F pfn = (F)g_real;
        void* data = 0;
        int ret;
        if (g_enter) g_enter(0x1fb0bc30, &data);
        ret = pfn(a, b);
        if (g_leave) g_leave(0x1fb0bc30, data, ret);
        return ret;
    }
}
