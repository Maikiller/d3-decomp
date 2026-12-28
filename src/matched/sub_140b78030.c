void sub_140b78000(void *);
void cleanup(void *);

extern "C" void sub_140b78030(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b78000(p);
}
