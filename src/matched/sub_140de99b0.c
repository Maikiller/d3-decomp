void sub_140de9a30(void *);
void cleanup(void *);

extern "C" void sub_140de99b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140de9a30(p);
}
