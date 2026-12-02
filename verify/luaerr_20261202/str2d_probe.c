#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
int __cdecl luaO_str2d(const char* s, double* r);
#include <ctype.h>
#undef __mb_cur_max
#undef _pctype
extern int __mb_cur_max;
extern unsigned short* _pctype;
int main(int argc, char** argv) {
    const char* v[] = {"0.7", "1", "12.5", "0,7"};
    int i; double r;
    if (argc > 1) printf("setlocale(LC_ALL, \"%s\") -> %s\n", argv[1], setlocale(LC_ALL, argv[1]));
    printf("__mb_cur_max %d  pctype['\0']=0x%04X pctype[' ']=0x%04X  strtod(\"0.7\")=%g\n", __mb_cur_max, _pctype[0], _pctype[' '], strtod("0.7", NULL));
    for (i = 0; i < 4; ++i) { r = -1; printf("luaO_str2d(\"%s\") = %d  r=%g\n", v[i], luaO_str2d(v[i], &r), r); }
    return 0;
}
