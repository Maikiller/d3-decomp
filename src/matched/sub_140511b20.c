typedef struct { float v[4]; } Rc;
extern char *sub_14036fb10(void);
extern char sub_140376bb0(void *p);
extern void sub_1401e2710(Rc *in, Rc *out, int a, int b);
extern float sub_140eac2e0(Rc *p);
extern float sub_140eabfa0(Rc *p);
extern void sub_140511fc0(void *self, int w, int h);

void sub_140511b20(char *self)
{
    if (sub_140376bb0(*(void **)(sub_14036fb10() + 0x48))) {
        struct { Rc in, out; } s;
        int w, h;
        s.in = *(Rc *)(self + 0x498);
        sub_1401e2710(&s.in, &s.out, 1, 1);
        w = (int)sub_140eac2e0(&s.out);
        h = (int)sub_140eabfa0(&s.out);
        if (w && h && (w != *(int *)(self + 0xa64) || h != *(int *)(self + 0xa68)))
            sub_140511fc0(self, w, h);
    }
}
