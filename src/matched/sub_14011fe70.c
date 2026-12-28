typedef union { struct { unsigned long l; long h; } u; __int64 q; } LI;
__declspec(dllimport) int __stdcall QueryPerformanceCounter(LI *);
struct G { char pad[8]; __int64 freq; char on; };
extern struct G *g_11fe70;
extern void sub_14011ff80(void);
extern __int64 sub_14011fa50(void);
__int64 sub_14011fe70(void)
{
    sub_14011ff80();
    if (g_11fe70->on) {
        LI t;
        QueryPerformanceCounter(&t);
        return t.q / g_11fe70->freq;
    }
    return sub_14011fa50();
}
