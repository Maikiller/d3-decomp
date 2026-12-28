void sub_14083b250(void *);
void cleanup(void *);

extern "C" void sub_14083b1d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14083b250(p);
}
