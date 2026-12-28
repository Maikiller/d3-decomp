void sub_140de4610(void *);
void cleanup(void *);

extern "C" void sub_140de48b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140de4610(p);
}
