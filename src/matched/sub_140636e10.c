void sub_140636f00(void *);
void cleanup(void *);

extern "C" void sub_140636e10(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140636f00(p);
}
