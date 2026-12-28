typedef struct { int x, y, z; } Point;
extern void sub_1405fa710(void *, Point *, int, void *);

void sub_1405f98c0(char *p, int id, void *out) {
    Point value;
    value.x = *(int *)(p + 0x8);
    value.y = *(int *)(p + 0xc);
    value.z = *(int *)(p + 0x10);
    sub_1405fa710(*(void **)p, &value, id, out);
}
