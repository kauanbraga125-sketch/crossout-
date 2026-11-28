#pragma once
#include <stdint.h>
extern "C" {
int32_t sceKernelOpen(const char*,int32_t,uint16_t);
int32_t sceKernelGetdents(int32_t,char*,int);
int32_t sceKernelClose(int32_t);
}
