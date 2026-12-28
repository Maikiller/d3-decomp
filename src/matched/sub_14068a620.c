void sub_14068a2c0(void *);
void cleanup(void *);

extern "C" void sub_14068a620(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14068a2c0(p);
}
