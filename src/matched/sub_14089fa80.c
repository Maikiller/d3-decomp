typedef struct { float x, y, z, a, b; } I;
typedef struct { float x, y; } V;
typedef struct { char p[0x18]; float ox, oy; } S;
static __forceinline void set(V *v, float x, float y) { v->x = x; v->y = y; }
static __forceinline void add(V *a, V *b) { a->x += b->x; a->y += b->y; }
void sub_14089fa80(S *s, I *i, int side, V *lo, V *hi)
{
    switch (side) {
    case 0:
        set(lo, ((float *)i)[0] - 1.25f, ((float *)i)[1] + 1.25f);
        set(hi, ((float *)i)[0] - 1.25f, ((float *)i)[4] - 1.25f);
        break;
    case 1:
        set(lo, ((float *)i)[3] + 1.25f, ((float *)i)[1] + 1.25f);
        set(hi, ((float *)i)[3] + 1.25f, ((float *)i)[4] - 1.25f);
        break;
    case 2:
        set(lo, ((float *)i)[0] + 1.25f, ((float *)i)[1] - 1.25f);
        set(hi, ((float *)i)[3] - 1.25f, ((float *)i)[1] - 1.25f);
        break;
    case 3:
        set(lo, ((float *)i)[0] + 1.25f, ((float *)i)[4] + 1.25f);
        set(hi, ((float *)i)[3] - 1.25f, ((float *)i)[4] + 1.25f);
        break;
    }
    lo->x = s->ox + lo->x;
    lo->y = s->oy + lo->y;
    add(hi, (V *)&s->ox);
}
