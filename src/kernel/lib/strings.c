#include <stddef.h>
#include <stdint.h>

#include "strings.h"

void* memset(void* dest, int value, size_t count)
{
  void* dst = dest;

  __asm__ volatile ("rep stosb"
    : "+D"(dst), "+c"(count)
    : "a"(value)
    : "memory");
  return dest;
}

void* memcpy(void* dest, const void* src, size_t count)
{
  void* dst = dest;

  __asm__ volatile ("rep movsb"
    : "+D"(dst), "+S"(src), "+c"(count)
    :
    : "memory");
  return dest;
}

void* memmove(void* dest, const void* src, size_t count)
{
  uintptr_t dst_addr = (uintptr_t)dest;
  uintptr_t src_addr = (uintptr_t)src;

  if (dst_addr <= src_addr || dst_addr >= src_addr + count)
    return memcpy(dest, src, count);

  /* Overlap with dest after src: copy backwards (DF = 1), then restore DF = 0. */
  void* dst = (unsigned char*)dest + count - 1;
  const void* source = (const unsigned char*)src + count - 1;

  __asm__ volatile ("std\n\t"
    "rep movsb\n\t"
    "cld"
    : "+D"(dst), "+S"(source), "+c"(count)
    :
    : "memory");
  return dest;
}

int memcmp(const void* lhs, const void* rhs, size_t count)
{
  const unsigned char* a = lhs;
  const unsigned char* b = rhs;

  for (size_t i = 0; i < count; i++)
  {
    if (a[i] != b[i])
      return a[i] - b[i];
  }
  return 0;
}
