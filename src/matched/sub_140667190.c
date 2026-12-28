void sub_140666f40(void *);
void cleanup(void *);

extern "C" void sub_140667190(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140666f40(p);
}
