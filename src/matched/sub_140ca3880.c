extern int sub_140ca3c70(void *, int);

struct Part { void *p; int busy; int init(int n) { if (busy) return 0x1c; int r = sub_140ca3c70(this, n); if (r) return r; return 0; } };
struct Obj { void *data; int state; Part part; };
int sub_140ca3880(Obj *p, void *data)
{
    p->data = data;
    p->state = 0;
    int r = p->part.init(0x40);
    if (r) return r;
    return 0;
}
