void sub_140918e40(void *);
void cleanup(void *);

extern "C" void sub_1409190a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140918e40(p);
}
