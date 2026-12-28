typedef struct O O;
struct VT { void *f0, *f1; int (*size)(O *); void *f3[30]; int (*load)(O *, char *, char *, void *); };
struct O { struct VT *vt; };
typedef struct { char b[0xc0]; } It;
int sub_140189ca0(void *, int *, __int64);
void sub_140189640(It *, O *, int);
int sub_1406f8090(void *self, char *base, char *desc, void *ctx)
{
    O *obj = *(O **)(desc + 0x38);
    int count = *(int *)(desc + 0x44);
    int stride = obj->vt->size(obj);
    It it;
    int i, r;
    if (desc[0x30] & 8) {
        int n;
        r = sub_140189ca0(ctx, &n, *(short *)(desc + 0x4e));
        if (r) return r;
        if (n > count) return 2;
        count = n;
        *(int *)(base + *(int *)(desc + 0x48)) = n;
    }
    sub_140189640(&it, obj, 0);
    for (i = 0; i < count; i++) {
        r = obj->vt->load(obj, base + i * stride, desc, ctx);
        if (r) return r;
    }
    return 0;
}
