void sub_14073d9a0(void *);
void cleanup(void *);

extern "C" void sub_14073d980(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14073d9a0(p);
}
