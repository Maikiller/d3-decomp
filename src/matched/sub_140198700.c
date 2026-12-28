struct O { void *a, *b; };
void ctor(O*, const char*, int, int, void*); int g(O*, int);
int sub_140198700(const char *s, int def) {
    if (s && *s) { O o; ctor(&o, s, -1, 0, 0); return g(&o, def); }
    return def;
}
