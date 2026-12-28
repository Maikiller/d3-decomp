void sub_14090c900(void *);
void cleanup(void *);

extern "C" void sub_14090c9c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14090c900(p);
}
