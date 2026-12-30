extern char g_140fc78c0[], g_140fc6ead[], g_141142010[];
void sub_140c1ad60(char *, int, char *, int, char *, char *);
void sub_1409f6c80(int *p, int index, char * message) {
    if (*p && index >= *p)
        sub_140c1ad60(g_141142010, index, g_140fc6ead, 0, g_140fc78c0, message);
}
