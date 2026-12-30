struct sub_140b780c0 { ~sub_140b780c0(); };
struct Entry { void *header[2]; sub_140b780c0 data; ~Entry() {} };
struct Pool { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void release(void *); };
void sub_140be9b70(Pool *p, Entry *const q) {
    Entry *x = q;
    if (x) {
        x->~Entry();
        p->release(x);
    }
}
