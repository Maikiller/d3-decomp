void sub_140636f70(void *);
void cleanup(void *);

extern "C" void sub_140636e30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140636f70(p);
}
