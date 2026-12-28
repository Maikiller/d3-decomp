typedef struct O O;
typedef struct { char p[0x60]; long (*Create)(O*, void*, int, void*, void*); } VT;
struct O { VT* vt; };
typedef struct { char p0[0x110]; void* dst; int cur; int p11c; void* src; int size; int next; char data[0x560]; void* out; } S;
typedef struct { char p[0x210]; void* a; char p1[8]; S* s; } M;
void sub_140393e30(void*, void*);
void sub_1401754a0(void*, void*, int);
void sub_140393c60(char* t, M* m)
{
    S* s = m->s;
    if (s->src) {
        O* o;
        s->cur = s->next;
        o = *(O**)(t + 0x98);
        long (*fn)(O*, void*, int, void*, void*) = o->vt->Create;
        if (fn(o, s->src, s->size, 0, &s->out) >= 0) {
            sub_140393e30(&s->src, m->a);
            sub_1401754a0(s->dst, s->data, 0x560);
        }
    }
}
