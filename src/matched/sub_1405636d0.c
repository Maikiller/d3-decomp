typedef void (*Fn)(void*, int);
Fn** sub_140197f60(void*);
extern char g_14151ac60[], g_14151aa50[];
void sub_1405636d0(void) {
    Fn **p = sub_140197f60(g_14151ac60);
    (*p)[9](p, 0);
    p = sub_140197f60(g_14151aa50);
    (*p)[9](p, 0);
}
