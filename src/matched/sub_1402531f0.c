void sub_140253380(void *);
void cleanup(void *);

extern "C" void sub_1402531f0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140253380(p);
}
