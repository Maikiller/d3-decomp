extern char g_1414648d0[];
extern void sub_14011d430(void);
extern void sub_140120240(void *, void (*)(void), int);
extern void (*g_1413de058)(void *, void *, void *, void *);
void sub_1401190a0(void *a, void *b, void *c, void *d)
{
    sub_140120240(g_1414648d0, sub_14011d430, 0);
    g_1413de058(a, b, c, d);
}
