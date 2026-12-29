extern void *g_1414124d8;
extern void (*g_1414124d0)(void *, void *, int, int, unsigned char, void *, int);
struct Owner { void *type, *value; ~Owner(); };
inline Owner::~Owner() {
    if (value) g_1414124d0(g_1414124d8, value, 0, 0, 1, 0, 0);
}
void sub_140bc44b0(Owner *p) {
    p->~Owner();
}
