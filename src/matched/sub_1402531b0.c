void sub_1402532a0(void *);
void cleanup(void *);

extern "C" void sub_1402531b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1402532a0(p);
}
