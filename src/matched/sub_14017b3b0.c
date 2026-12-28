extern void *g_14146dd40;
extern void sub_140179970(void *);
extern void sub_140175470(void *, int);
void sub_14017b3b0(void)
{
    void *p = g_14146dd40;
    if (p) {
        sub_140179970(p);
        sub_140175470(p, 0x68);
    }
    g_14146dd40 = 0;
}
