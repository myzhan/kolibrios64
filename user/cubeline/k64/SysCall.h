#pragma once
// Overloads called by main.cpp and fps.cpp, replacing the int 40h ABI.
static int SysCall(int);
static int SysCall(int, int);
static int SysCall(int, int, int);
static int SysCall(int, int, int, int);
static int SysCall(int, int, int, int, int);
