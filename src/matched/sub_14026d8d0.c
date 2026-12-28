void sub_14026d8f0(void *);
void cleanup(void *);

extern "C" void sub_14026d8d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14026d8f0(p);
}
