void sub_140363ab0(void *);
void cleanup(void *);

extern "C" void sub_140363a30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140363ab0(p);
}
