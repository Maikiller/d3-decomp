extern char g_1416234a0[];
char * sub_140197cc0(char *);
int sub_140268a00(char *);
void sub_14036d330(char *), sub_14036cca0(int);
void sub_14036c4f0(char * p) {
    int id = sub_140268a00(sub_140197cc0(g_1416234a0));
    if (id == -1) sub_14036d330(p);
    else sub_14036cca0(id);
}
