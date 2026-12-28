void sub_1407f8120(void *);
void cleanup(void *);

extern "C" void sub_140526530(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1407f8120(p);
}
