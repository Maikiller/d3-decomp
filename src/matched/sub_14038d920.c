struct IU { virtual long QI(const void*, void**); virtual unsigned long AddRef(); virtual unsigned long Release(); };
void mem_free(void*, int);
struct O { char pad[0x10]; IU* a10; IU* a18; IU* a20; IU* a28; IU* a30; IU* a38; IU* a40; IU* a48; };
#define REL(m) if (p->m) p->m->Release(); p->m = 0;
void f(void* self, O* p)
{
    if (p) {
        REL(a40) REL(a38) REL(a30) REL(a18) REL(a10) REL(a28) REL(a20) REL(a48)
        mem_free(p, 0);
    }
}
