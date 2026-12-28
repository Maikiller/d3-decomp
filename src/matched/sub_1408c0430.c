typedef struct { char pad[0x18]; int bits; } A;
extern int sub_140189ca0(void *b, unsigned int *out, int bits);
extern float sub_140189bc0(unsigned short *h);

int sub_1408c0430(A *a, void *b, char *c)
{
    unsigned int v;
    unsigned short h;
    int r = sub_140189ca0(b, &v, a->bits);
    if (r)
        return r;
    h = (unsigned short)v;
    *(float *)(c + 0xc) = sub_140189bc0(&h);
    return 0;
}
