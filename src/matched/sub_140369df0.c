typedef unsigned __int64 u64;
typedef struct { int t; char pad[36]; } It;
typedef struct { char pad[16]; It *items; u64 n; char pad2[8]; } El;
typedef struct { El *e; u64 n; } Arr;
typedef struct { char pad[8]; int flag; } G;
extern G *g_141672b18;
void sub_140369df0(int a, Arr *arr)
{
    G *g = g_141672b18;
    unsigned int i, j;
    if (g && !a) {
        for (i = 0; i < arr->n; i++) {
            El *e = &arr->e[i];
            for (j = 0; j < e->n; j++) {
                if (e->items[j].t == 0x10) {
                    g->flag = 1;
                    return;
                }
            }
        }
    }
}
