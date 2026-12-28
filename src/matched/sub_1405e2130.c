extern "C" void sub_14020b720(void *);
extern "C" void sub_140175be0(void *);
struct Z { char z[8]; __forceinline ~Z() { sub_14020b720(this); } };
struct Y { Z z; };
struct V { char x[16]; Y y; };
struct Node { Node *next; V v; };
struct H { unsigned __int64 n; Node **b; };
extern "C" void sub_1405e2130(H *h)
{
    if (h->b) {
        for (unsigned __int64 i = 0; i < h->n; ++i) {
            Node *p = h->b[i];
            while (p) {
                Node *nx = p->next;
                p->~Node();
                sub_140175be0(p);
                p = nx;
            }
        }
        sub_140175be0(h->b);
        h->b = 0;
    }
}
