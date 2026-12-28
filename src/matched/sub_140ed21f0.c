void sub_140ed1e50(void *);
void cleanup(void *);

extern "C" void sub_140ed21f0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ed1e50(p);
}
