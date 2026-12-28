void sub_140c1d010(void *);
void cleanup(void *);

extern "C" void sub_140b7e030(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140c1d010(p);
}
