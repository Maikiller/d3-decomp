extern int sub_140189ea0(void *b, int *out);
extern int sub_140189ca0(void *b, unsigned int *out, int bits);
extern float sub_140189bc0(unsigned short *h);

int sub_1408c0480(void *a, void *b, char *c)
{
    int t;
    unsigned int v;
    unsigned short h;
    int r = sub_140189ea0(b, &t);
    if (r)
        return r;
    r = sub_140189ca0(b, &v, t ? 16 : 32);
    if (r)
        return r;
    if (t) {
        h = (unsigned short)v;
        *(float *)(c + 0xc) = sub_140189bc0(&h);
        return 0;
    }
    *(unsigned int *)(c + 0xc) = v;
    return 0;
}
