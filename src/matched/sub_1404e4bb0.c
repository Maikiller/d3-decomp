extern char *g_obj;
void sub_1407ea7e0(void);
void sub_1404e43c0(void *, int);
void sub_1404e38d0(void *, int);
void f(char *s)
{
    unsigned t = *(unsigned *)(g_obj + 0x54);
    if (*(unsigned *)(s + 0x1dc) <= t) {
        sub_1407ea7e0();
        sub_1404e43c0(s, 0);
        unsigned t2 = *(unsigned *)(g_obj + 0x54);
        if (t2 >= *(unsigned *)(s + 0x1e0) || *(unsigned *)(s + 0x1e4) == t) {
            sub_1404e38d0(s, 0xc);
            *(unsigned *)(s + 0x1e0) = t2 + 0xc;
        }
    }
    (*(void (**)(void *))(*(char **)s + 0x168))(s);
}
