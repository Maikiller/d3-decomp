struct Object { char bytes[0xa8]; Object(); ~Object(); };
void *operator new(unsigned __int64) throw();
extern int g_141707b10;
extern void (*g_140fc18e8)(int, Object *);
void sub_14071e2d0(void) {
    g_140fc18e8(g_141707b10, new Object);
}
