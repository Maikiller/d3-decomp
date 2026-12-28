typedef struct N { char p[8]; void *owner; char q[0x228]; struct N *next; } N;
extern char *g_141680fb0;
void sub_14040a3d0(N*);
void sub_140409510(N**, N*);
static __forceinline void Del(N **list, N *n)
{
    sub_14040a3d0(n);
    sub_140409510(list, n);
}
void sub_140409490(void *a)
{
    char *g = g_141680fb0;
    if (g && a) {
        N **list = (N**)(g + 0x80);
        if (list) {
            N *n = *list;
            while (n) {
                N *cur = n;
                n = n->next;
                if (cur->owner == a) {
                    Del(list, cur);
                }
            }
        }
    }
}
