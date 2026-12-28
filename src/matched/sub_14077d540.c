typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct N { struct N *next; int key; int val; } N;
typedef struct { char p[0x10]; N **tbl; } T;
#pragma code_seg(".aux")
static __inline u64 hash(int k)
{
    return (u64)(u32)(k >> 12) ^ (u32)k;
}
static __inline N *find(T **pt, int k)
{
    N *n;
    for (n = (*pt)->tbl[hash(k) % 512]; n; n = n->next)
        if (n->key == k) return n;
    return 0;
}
#pragma code_seg()
int sub_14077d540(void *u, T **pt, int k, int *out)
{
    N *n = find(pt, k);
    if (n) {
        *out = n->val;
        return 1;
    }
    return 0;
}
