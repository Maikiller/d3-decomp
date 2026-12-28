void sub_1406373c0(void *);
void cleanup(void *);

extern "C" void sub_1406371e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406373c0(p);
}
