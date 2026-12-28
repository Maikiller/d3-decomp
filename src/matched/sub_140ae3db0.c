void sub_140ad3b30(void *);
void cleanup(void *);

extern "C" void sub_140ae3db0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ad3b30(p);
}
