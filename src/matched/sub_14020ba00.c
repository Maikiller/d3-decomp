void sub_14020b720(void *);
void cleanup(void *);

extern "C" void sub_14020ba00(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14020b720(p);
}
