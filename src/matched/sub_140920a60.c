void sub_1409ae1f0(void *);
void cleanup(void *);

extern "C" void sub_140920a60(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409ae1f0(p);
}
