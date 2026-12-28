extern void sub_1401eaac0(void *p);
extern void *sub_140197fb0(void *p);
extern void sub_140412e30(void *p, int a, int b, int c, int d);

void sub_1405150b0(char *p)
{
    void *w;
    sub_1401eaac0(p);
    w = sub_140197fb0(p + 0xc68);
    sub_140412e30(w, 0, 0, 0, 1);
}
