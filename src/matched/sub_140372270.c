void sub_140372290(void *);
void cleanup(void *);

extern "C" void sub_140372270(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140372290(p);
}
