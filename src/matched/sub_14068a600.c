void sub_1407f8570(void *);
void cleanup(void *);

extern "C" void sub_14068a600(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1407f8570(p);
}
