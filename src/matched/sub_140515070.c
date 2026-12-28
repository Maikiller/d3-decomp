typedef struct { char pad[0xa68]; int v; } R;
extern R *sub_140197fb0(void *p);
extern void *sub_140198140(void *p);
extern void sub_1401fb900(void *p, int v);

void sub_140515070(char *self, void *a)
{
    int v = sub_140197fb0(a)->v;
    void *w = sub_140198140(self + 0xa60);
    sub_1401fb900(w, v);
}
