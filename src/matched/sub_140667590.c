void sub_140482bc0(void *);
void cleanup(void *);

extern "C" void sub_140667590(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140482bc0(p);
}
