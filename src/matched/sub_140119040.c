extern char g_1414648d8[];
extern void sub_14011d430(void);
extern void sub_140120240(void *, void (*)(void), int);
extern void (*g_1413de050)(void *, void *, void *, void *);
void sub_140119040(void *a, void *b, void *c, void *d)
{
    sub_140120240(g_1414648d8, sub_14011d430, 0);
    g_1413de050(a, b, c, d);
}
