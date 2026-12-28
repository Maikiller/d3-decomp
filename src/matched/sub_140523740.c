void sub_140523680(void *);
void cleanup(void *);

extern "C" void sub_140523740(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140523680(p);
}
