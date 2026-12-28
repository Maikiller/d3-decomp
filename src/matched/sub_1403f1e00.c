typedef unsigned __int64 u64;
typedef struct { u64 id; char p[0x818]; } S;
typedef struct { char p0[0xc]; int idx; char p1[4]; int arr[7]; S s[6][2]; } G;
extern G *g;
int sub_1403f1e00(u64 *key, int *out)
{
    G *m = g;
    u64 k = *key;
    int i, j;
    for (i = 0; i < 6; ++i)
        for (j = 0; j < 2; ++j)
            if (m->s[i][j].id == k) {
                int t = m->arr[m->idx];
                out[1] = 0;
                if (t == 4) { out[0] = j + i * 2; return 0xe; }
                out[0] = j + 2 * (i + 6 * t);
                return 0x12;
            }
    return -1;
}
