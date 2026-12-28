void sub_140381ab0(void *);
void cleanup(void *);

extern "C" void sub_1406dc0b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140381ab0(p);
}
