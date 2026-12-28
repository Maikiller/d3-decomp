void sub_140b86c00(void *);
void cleanup(void *);

extern "C" void sub_140b86c10(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b86c00(p);
}
