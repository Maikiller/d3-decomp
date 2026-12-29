typedef unsigned __int64 U;
typedef int (*Fn)(U, U, U, int);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, U *);
extern int (*g_14185e468)(unsigned, U, int);
extern void *g_1414230c8;
extern unsigned char g_1414230d0;
int sub_1400165e0(U a, U b, U c, int d)
{
    struct { Fn fn; U cookie; int result; } s;
    if (g_14185e458 && !g_1414230c8 && !(int)g_1414230d0) {
        g_1414230c8 = g_14185e458(0xe5ceae41);
        g_1414230d0 = 1;
    }
    if (!g_1414230c8) return -3;
    s.fn = (Fn)g_1414230c8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xe5ceae41, &s.cookie);
    s.result = s.fn(a, b, c, d);
    g_14185e468 && g_14185e468(0xe5ceae41, s.cookie, s.result);
    return s.result;
}
