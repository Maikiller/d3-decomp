void sub_140637050(void *);
void cleanup(void *);

extern "C" void sub_140636e70(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140637050(p);
}
