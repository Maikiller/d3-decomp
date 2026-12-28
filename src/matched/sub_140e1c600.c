void sub_1409353b0(void *);
void cleanup(void *);

extern "C" void sub_140e1c600(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409353b0(p);
}
