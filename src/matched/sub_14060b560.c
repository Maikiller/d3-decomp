void sub_14028a8d0(void *);
void cleanup(void *);

extern "C" void sub_14060b560(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14028a8d0(p);
}
