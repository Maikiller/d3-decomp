typedef struct { int id; char p[0x18]; float start, len; int tag; unsigned char flags; } A;
typedef struct { int id; float t; int tag; } K;
int sub_1403c6060(const A *a, const K *k)
{
    if (a->id == k->id) {
        float t = k->t;
        if (t > 1e-06f) {
            float s = a->start;
            if (!(t >= s)) return 1e-06f;
            if ((a->flags & 1) && t > s + a->len) return 1e-06f;
        }
        return k->tag == a->tag;
    }
    return 1e-06f;
}
