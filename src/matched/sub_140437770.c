typedef struct Obj Obj;
typedef struct { void (*fn)(Obj *, int); } VT;
struct Obj { VT *vt; };
typedef struct { char pad[0x20]; Obj **data; unsigned long long count; } Mgr;
extern Mgr *g_1416c5bd8;

void sub_140437770(void)
{
    Mgr *m = g_1416c5bd8;
    if (m) {
        unsigned int i;
        for (i = 0; i < m->count; i++) {
            Obj *o = m->data[i];
            if (o) {
                o->vt->fn(o, 5);
                m = g_1416c5bd8;
            }
            m->data[i] = 0;
        }
        m->count = 0;
    }
}
