void sub_14026d800(void *);
void cleanup(void *);

extern "C" void sub_14026d7c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14026d800(p);
}
