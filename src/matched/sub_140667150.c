void sub_140666df0(void *);
void cleanup(void *);

extern "C" void sub_140667150(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140666df0(p);
}
