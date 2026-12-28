void sub_140b1dd00(void *);
void cleanup(void *);

extern "C" void sub_140b1dcb0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b1dd00(p);
}
