typedef struct { int l, t, r, b; } R;
typedef struct { int x, y; } P;
typedef struct { float l, t, r, b; } F;
typedef struct { __int64 a, b; } Q;
extern void f_1e2820(R *a, P *pt);
extern void f_1e2560(R *a, F *out);
extern void f_512020(char *o);
extern int f_58f1a0(void);
extern void f_58cf70(void *a, F *r, int flag);
void f(char *o, R *rc)
{
    int flag = 0;
    F *out;
    if (rc->l != rc->r && rc->t != rc->b) {
        R a;
        R b;
        P pt;
        out = (F *)(o + 0xa74);
        a = *(R *)(o + 0x498);
        b = *rc;
        f_1e2820(&a, &pt);
        b.l += pt.x;
        b.r += pt.x;
        b.t += pt.y;
        b.b += pt.y;
        f_1e2560(&b, out);
    } else {
        out = (F *)(o + 0xa74);
        ((Q *)out)->a = 0;
        ((Q *)out)->b = 0;
    }
    f_512020(o);
    if (f_58f1a0()) {
        if (out->r - out->l >= 1.0f) {
            if (out->b - out->t >= 1.0f)
                flag = 1;
        }
    }
    f_58cf70(o + 0x30, out, flag);
}
