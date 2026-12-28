void sub_140ecd110(void *);
void cleanup(void *);

extern "C" void sub_140ecd330(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ecd110(p);
}
