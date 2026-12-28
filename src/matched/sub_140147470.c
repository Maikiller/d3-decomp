void sub_140146b30(void *);
void cleanup(void *);

extern "C" void sub_140147470(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140146b30(p);
}
