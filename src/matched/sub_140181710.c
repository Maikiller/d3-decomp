typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
u32 sub_140180d60(void *self, u64 k);
void sub_140171830(int a, const char *f, int line, int d);
__declspec(noreturn) void sub_140176250(int a);
extern const char g_140fc6ead[];
struct Node { struct Node *next; struct Node **pprev; void *x; u64 key; };
void sub_140181710(char *self, struct Node *n)
{
    struct Node **pp; struct Node *nx;
    if ((n->key >> 1) == *(u64 *)(self + 0x48))
        *(int *)(self + 0x50) = 1;
    pp = n->pprev;
    nx = n->next;
    if (pp) {
        *pp = nx;
    } else {
        u32 b = sub_140180d60(self, n->key >> 1);
        if (*(struct Node **)(self + 0x70 + (u64)b * 8) != n) {
            sub_140171830(0, g_140fc6ead, 0x3dc, 1);
            sub_140176250(1);
        }
        *(struct Node **)(self + 0x70 + (u64)b * 8) = nx;
    }
    if (nx) nx->pprev = pp;
}
