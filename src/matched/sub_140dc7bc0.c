typedef struct { int pad; int n; } Info;
typedef struct { void *pad0; Info *info; int **src; int **dst; int pad; int cnt; int idx; } S;
int sub_140dc7bc0(S *s, int ***out)
{
    int i;
    if (s->idx <= -1 || s->idx >= s->cnt) return 0;
    if (out) {
        Info *inf = s->info;
        for (i = 0; i < inf->n; i++)
            s->dst[i] = s->src[i] + s->idx;
        *out = s->dst;
    }
    return s->cnt - s->idx;
}
