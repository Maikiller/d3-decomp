void sub_140650950(void *);
void cleanup(void *);

extern "C" void sub_1406508c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140650950(p);
}
