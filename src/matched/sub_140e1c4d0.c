void sub_1409356b0(void *);
void cleanup(void *);

extern "C" void sub_140e1c4d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409356b0(p);
}
