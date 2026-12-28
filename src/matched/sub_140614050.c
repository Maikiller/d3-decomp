void sub_14097cf70(void *);
void cleanup(void *);

extern "C" void sub_140614050(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14097cf70(p);
}
