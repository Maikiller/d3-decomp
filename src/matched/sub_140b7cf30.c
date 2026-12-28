void sub_140b7cf20(void *);
void cleanup(void *);

extern "C" void sub_140b7cf30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b7cf20(p);
}
