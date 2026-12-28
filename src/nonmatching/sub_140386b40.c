void mem_free(void*, unsigned __int64);
void obj_dtor(void*);
struct E { void* a; void* t; };
void f(char* self)
{
    if (self) {
        E* e = (E*)self;
        for (int i = 0; i < 10; i++) {
            void* p = e[i].t;
            void* volatile t = p;
            if (p) { obj_dtor(p); mem_free(p, 0x58); }
            e[i].t = 0;
        }
    }
}
