void sub_140591360(void *);
void cleanup(void *);

extern "C" void sub_1405912e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140591360(p);
}
