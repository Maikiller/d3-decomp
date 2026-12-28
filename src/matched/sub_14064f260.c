typedef struct { int x, y, z; } Point;
extern void sub_14065b5e0(void *, Point *, int, void *);

void sub_14064f260(char *p, int id, void *out) {
    Point value;
    value.x = *(int *)(p + 0x8);
    value.y = *(int *)(p + 0xc);
    value.z = *(int *)(p + 0x10);
    sub_14065b5e0(*(void **)p, &value, id, out);
}
