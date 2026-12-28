void sub_1401f80f0(void *);
void cleanup(void *);

extern "C" void sub_1401f80d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401f80f0(p);
}
