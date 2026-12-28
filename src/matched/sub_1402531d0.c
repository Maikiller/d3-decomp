void sub_140253310(void *);
void cleanup(void *);

extern "C" void sub_1402531d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140253310(p);
}
