void sub_140b56050(void *);
void cleanup(void *);

extern "C" void sub_140b239c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b56050(p);
}
