typedef unsigned __int64 u64;
struct Chunk { Chunk *next; u64 used; char data[1]; };
struct A { int err; char pad[0x44]; Chunk *head; };
extern "C" Chunk *(*g_14140ee80)(u64);
extern "C" void *sub_140a3a5a0(A *a, u64 n) {
    Chunk *c = a->head;
    u64 used = c->used;
    if (used + n <= 0xff0) { c->used = used + n; return c->data + used; }
    Chunk *p = g_14140ee80(0x1000);
    if (!p) { a->err = 2; return 0; }
    p->next = a->head;
    a->head = p;
    p->used = n;
    return p->data;
}
