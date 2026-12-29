typedef struct { float x, y, z; } Point;
extern void sub_1402df060(Point *, Point *, Point *);

void sub_1402df700(void *p, unsigned index)
{
    Point *base = *(Point **)p;
    Point *pos = base + index;
    sub_1402df060(pos + 1, base + (*(__int64 *)((char *)p + 0x8)), pos);
    --(*(__int64 *)((char *)p + 0x8));
}
