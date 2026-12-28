void sub_140636fe0(void *);
void cleanup(void *);

extern "C" void sub_140636e50(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140636fe0(p);
}
