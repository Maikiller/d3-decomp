void sub_140ed02e0(void *);
void cleanup(void *);

extern "C" void sub_140ed0460(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ed02e0(p);
}
