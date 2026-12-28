void sub_14068a360(void *);
void cleanup(void *);

extern "C" void sub_14068a640(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14068a360(p);
}
