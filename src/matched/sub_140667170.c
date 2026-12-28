void sub_140666ea0(void *);
void cleanup(void *);

extern "C" void sub_140667170(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140666ea0(p);
}
