typedef struct { int x, y; } Pair;
extern void sub_1407696b0(int, Pair *);
extern int sub_140769280(void *);
int sub_140769290(void *p) {
    Pair v;
    sub_1407696b0(0xf, &v);
    return sub_140769280(p) * v.x * v.y;
}
