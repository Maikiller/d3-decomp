void sub_140552e70(void *);
void cleanup(void *);

extern "C" void sub_140552e30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140552e70(p);
}
