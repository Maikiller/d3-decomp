void sub_140de9910(void *);
void cleanup(void *);

extern "C" void sub_140de9990(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140de9910(p);
}
