struct N { N* next; int key; int pad; void* val; };
struct M { char p[0x18]; unsigned mask; char q[0xc]; N** tab; };
struct K { unsigned char lo; char p[3]; int hi; };
extern "C" {
M* sub_14025ef30(K*);
void sub_1401204a0(void*);
void sub_1401204b0(void*);
int sub_140832f30(void*);
void sub_1406dd9d0(void*);
void sub_140120200(int, void*);
void sub_14025ff50(K*);
}
struct Lock { void* l; __forceinline Lock(void* p); __forceinline ~Lock(); };
extern "C" void sub_14025e5c0(K* k)
{
    M* m = sub_14025ef30(k);
    if (m) {
        Lock lock((char*)m + 0x98);
        int key = k->hi;
        key = (key << 8) | k->lo;
        N* n;
        unsigned idx = (key >> 8) & m->mask;
        for (n = m->tab[idx]; n; n = n->next)
            if (n->key == key)
                break;
        if (n) {
            void* v = n->val;
            if (sub_140832f30(v) == 1)
                sub_1406dd9d0(v);
            else
                sub_140120200(-4, (char*)v + 0x10);
            sub_14025ff50(k);
        }
    }
}
Lock::Lock(void* p) : l(p) { sub_1401204a0(l); }
Lock::~Lock() { sub_1401204b0(l); }
