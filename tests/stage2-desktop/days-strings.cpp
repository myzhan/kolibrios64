// Exercise the same header used by the freestanding 21 days translation unit.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../user/21days/strings64.h"

int main() {
    string s;
    assert(s.empty() && !s.c_str()[0] && s=="");
    s+="\xc9\xcd\xbb";
    assert(s.length()==3 && s.substr(1,1)=="\xcd");
    assert(s.substr(3).empty() && s.substr(4,2).empty());
    assert(s.substr(1,99)=="\xcd\xbb" && s[3]==0);
    string copy=s;
    for(int i=0;i<12;i++) s+=s;
    assert(s.length()==12288 && s.substr(12285)==copy && !s[12288]);
    assert(copy=="\xc9\xcd\xbb");
    string assigned;
    assigned=s;
    s="";
    assert(s.empty() && assigned.length()==12288 && assigned!=s);

    assert(itos(0)=="0" && itos(-2147483647-1)=="-2147483648");
    assert(txt("%d %d %d %d",21,-5,0,2147483647)=="21 -5 0 2147483647");
    assert(txt("%c.%s [%c]",'a',"course",'X')=="a.course [X]");
    assert(txt("%s    %s","a","b")=="a    b");
    assert(txt("[%c] %s",' ',"item")=="[ ] item");
    assert(txt(" %d%\n",90)==" 90%\n");
    assert(txt("%s %s","first")=="first %s");
    assert(txt("unchanged%",42)=="unchanged%");
    puts("PASS 21 days CP866 strings, slicing, growth and status formatting");
}
