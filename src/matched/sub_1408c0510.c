typedef struct { char pad[0x18]; int bits; } A;
extern int sub_140189ca0(void *b, void *out, int bits);

int sub_1408c0510(A *a, void *b, char *c)
{
    return sub_140189ca0(b, c + 0xc, a->bits);
}
