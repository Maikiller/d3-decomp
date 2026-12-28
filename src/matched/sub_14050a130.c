typedef struct { float x, y, z, w; } V;
char *F(char *p);
void G(void *x, V *a, V *b);
void sub_14050a130(char *o, void *x)
{
    char *s = F(o + 0xaf0);
    V v;
    v.x = *(float *)(s + 0x9f4);
    v.y = *(float *)(s + 0x9f8);
    v.z = *(float *)(s + 0x9fc);
    v.w = *(float *)(s + 0xa00);
    G(x, &v, &v);
}
