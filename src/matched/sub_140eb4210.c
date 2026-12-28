typedef struct N { float x, y, z, r; char p[0x10]; struct N *c[2]; } N;
N *sub_140eb4210(void *ctx, N *n, N *self, float *best)
{
    if (n) {
        float dy = self->y - n->y;
        float dx = self->x - n->x;
        float dz = self->z - n->z;
        float rr = n->r + self->r;
        float d = dy * dy + dx * dx + dz * dz - rr * rr;
        if (d < *best) {
            N *res;
            int i, cnt;
            if (n->c[1]) cnt = 2;
            else if (n->c[0]) cnt = 1;
            else { *best = d; return n; }
            res = 0;
            for (i = 0; i < cnt; i++) {
                if (n->c[i] != self) {
                    N *h = sub_140eb4210(ctx, n->c[i], self, best);
                    if (h) res = h;
                }
            }
            return res;
        }
    }
    return 0;
}
