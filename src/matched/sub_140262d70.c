extern void ** sub_1401ba3b0(void);
extern void sub_1401ba4e0(void **, void *, void **);
extern void * g_14162e630;
extern int g_1413eea0c;
extern int g_1413eea08;

void sub_140262d70(void)
{
    void **src = sub_1401ba3b0();
    if (&g_14162e630 != src)
        sub_1401ba4e0(&g_14162e630, *src, src + 1);
    g_1413eea08 = -1;
    g_1413eea0c = -1;
}
