void sub_140e25760(void *);
void cleanup(void *);

extern "C" void sub_140e259c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e25760(p);
}
