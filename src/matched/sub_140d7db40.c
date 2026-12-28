typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { void *base; int size; } CR;
typedef struct { char p0[0x200]; int curRange; int p1; void *code; int IP; int codeSize; char p2[0x68]; CR t[3]; } E;
int sub_140d7db40(E *e, int range, int IP)
{
    CR *c = &e->t[range - 1];
    e->code = c->base;
    e->codeSize = c->size;
    e->IP = IP;
    e->curRange = range;
    return 0;
}
