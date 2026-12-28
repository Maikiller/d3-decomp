void sub_1403531f0(void *);
void cleanup(void *);

extern "C" void sub_1403531d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1403531f0(p);
}
