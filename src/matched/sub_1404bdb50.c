struct G { char p[0x14e4]; int t; int lock; };
extern struct G *g_obj;
extern void *find(void);
extern int now(void);
extern float dur(void *);
extern const float g_k;
void sub_1404bdb50(void) {
    void *o = find();
    if (o) {
        int t = now();
        if (!g_obj->lock) {
            float d = dur(o) * 1000.0f;
            g_obj->t = t + (int)(__int64)d;
        }
    }
}
