void sub_1406e8020(void *);
void cleanup(void *);

extern "C" void sub_140de1a10(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406e8020(p);
}
