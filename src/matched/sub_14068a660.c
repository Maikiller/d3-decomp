void sub_14068a440(void *);
void cleanup(void *);

extern "C" void sub_14068a660(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14068a440(p);
}
