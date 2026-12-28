#include <xmmintrin.h>
struct Node;
struct Link { void *p0; Node *node; char p[8]; Link *next; char *pad; };
struct It { char p[0x18]; It *next; struct L2 *c; };
struct L2 { void *p; Node *node; char q[8]; L2 *next; L2 *c; };
struct E { char p0[0x18]; E *next; struct C *c; };
struct C { void *p; Node *node; };
struct Node { E *first; char p0[0x18]; __m128 v; char p1[0x20]; __m128 d; char p2[8]; int state; };
struct T {
    char p0[0x20]; E *out[128]; int n; char p1[0x404]; Node *st[128]; int ns; char p2[0x24]; __m128 th;
};
void sub_140e50af0(T *t, const __m128 *pl, E *link, Node *node)
{
    E *end, *it;
    node->state = 2;
    t->st[t->ns] = node;
    t->ns++;
    if (!link) { end = node->first; it = end; }
    else { end = link; it = link->next; }
    do {
        C *c = it->c;
        Node *ch = c->node;
        if (ch->state == 0) {
            __m128 m = _mm_mul_ps(ch->v, *pl);
            __m128 s = _mm_add_ps(_mm_shuffle_ps(m, m, 0x55), _mm_shuffle_ps(m, m, 0));
            s = _mm_add_ps(s, _mm_shuffle_ps(m, m, 0xaa));
            s = _mm_sub_ps(s, ch->d);
            if (_mm_movemask_ps(_mm_cmplt_ps(t->th, s)) == 0xf)
                sub_140e50af0(t, pl, (E*)c, ch);
            else {
                t->out[t->n] = it;
                t->n++;
            }
        }
        it = it->next;
    } while (it != end);
}
