#pragma once
static __SIZE_TYPE__ strlen(const char *s) {
    const char *end = s;
    while (*end) ++end;
    return end - s;
}
