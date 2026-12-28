void sub_14095a2d0(void *);
void cleanup(void *);

extern "C" void sub_14060b360(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14095a2d0(p);
}
