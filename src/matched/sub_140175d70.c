void sub_140175dd0(void *);
void cleanup(void *);

extern "C" void sub_140175d70(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140175dd0(p);
}
