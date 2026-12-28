void sub_140b33060(void *);
void cleanup(void *);

extern "C" void sub_140b33040(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b33060(p);
}
