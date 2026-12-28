void sub_140113190(void *);
void cleanup(void *);

extern "C" void sub_1409fc5a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140113190(p);
}
