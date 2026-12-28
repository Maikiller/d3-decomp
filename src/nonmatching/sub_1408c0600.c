typedef struct { char pad[0x10]; unsigned __int64 cap, pos; } B;
extern float sub_140189c00(void);
extern void sub_14018a2a0(B *b, int f);
extern void sub_140189b70(unsigned short *h, float x);
extern void sub_14018a0d0(B *b, unsigned int v, unsigned __int64 bits);

int sub_1408c0600(void *a, B *b, char *c)
{
    float x = *(float *)(c + 0xc);
    int bits = 16;
    unsigned int v;
    unsigned short h;
    if (x >= sub_140189c00() || !(x > -sub_140189c00()))
        bits = 32;
    if ((unsigned int)(bits + 1) + b->pos > b->cap)
        return 0;
    sub_14018a2a0(b, bits == 16);
    if (bits == 16) {
        sub_140189b70(&h, x);
        v = h;
    } else {
        v = *(unsigned int *)(c + 0xc);
    }
    sub_14018a0d0(b, v, (unsigned int)bits);
    return 1;
}
