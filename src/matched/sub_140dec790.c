void sub_1409353b0(void *);
void cleanup(void *);

extern "C" void sub_140dec790(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409353b0(p);
}
