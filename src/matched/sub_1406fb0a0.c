typedef struct X { char pad[0x60]; int shift; } X;
typedef struct Y { char pad[0x20]; X *x; } Y;
extern const char unk_140fce488[];
extern const char unk_140fe84b8[];
extern void sub_14017dbf0(void *, const char *);
void sub_1406fb0a0(void *a, Y *y, int *p, void *obj)
{
    sub_14017dbf0(obj, ((*p >> y->x->shift) & 1) ? unk_140fe84b8 : unk_140fce488);
}
