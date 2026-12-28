void sub_1409fc500(void *);
void cleanup(void *);

extern "C" void sub_1409fc580(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409fc500(p);
}
