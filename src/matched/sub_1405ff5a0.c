typedef struct Obj { struct Vt* vt; } Obj;
struct Vt { void* f[10]; void (*m)(Obj*, void*); };
char* sub_1405db520(void);
void* sub_1405f8d60(void* a, void* b);
void sub_1405ff5a0(void)
{
    Obj* o = *(Obj**)(sub_1405db520() + 0x28);
    void (*m)(Obj*, void*) = o->vt->m;
    char x;
    void* volatile p = &x;
    m(o, sub_1405f8d60(&x, &x));
}
