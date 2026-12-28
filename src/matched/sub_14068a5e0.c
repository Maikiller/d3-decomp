void sub_1407f8290(void *);
void cleanup(void *);

extern "C" void sub_14068a5e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1407f8290(p);
}
