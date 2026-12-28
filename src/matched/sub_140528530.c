void sub_1405280f0(void *);
void cleanup(void *);

extern "C" void sub_140528530(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405280f0(p);
}
