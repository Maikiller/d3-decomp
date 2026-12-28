extern void sub_140b7b7d0(char *, unsigned);
extern void sub_140c1ad60(const char *, int, const char *, int, const char *, ...);

void sub_140c05af0(unsigned error)
{
    char message[0x100];
    sub_140b7b7d0(message, error);
    sub_140c1ad60("casc", 4, "", 0, "Failed to bind KMT shared memory. Error (%u): %s", error, message);
}
