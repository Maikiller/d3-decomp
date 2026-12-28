void sub_1401ff980(void *);
void cleanup(void *);

extern "C" void sub_140637550(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401ff980(p);
}
