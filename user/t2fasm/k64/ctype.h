#pragma once
inline bool isspace(int c) { return c==' ' || (c>=9 && c<=13); }
inline int tolower(int c) { return c>='A' && c<='Z'?c+32:c; }
