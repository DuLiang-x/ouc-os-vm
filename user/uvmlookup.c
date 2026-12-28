#include "kernel/types.h"
#include "user/user.h"

// Convert a hexadecimal string into a virtual address.
static int
parse_hex(const char *s, uint64 *va)
{
  uint64 value = 0;
  int digit;

  if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
    s += 2;

  if(*s == '\0')
    return -1;

  while(*s){
    if(*s >= '0' && *s <= '9')
      digit = *s - '0';
    else if(*s >= 'a' && *s <= 'f')
      digit = *s - 'a' + 10;
    else if(*s >= 'A' && *s <= 'F')
      digit = *s - 'A' + 10;
    else
      return -1;

    // Prevent integer overflow.
    if(value > ((uint64)-1 >> 4))
      return -1;

    value = (value << 4) | digit;
    s++;
  }

  *va = value;
  return 0;
}

int
main(int argc, char *argv[])
{
  uint64 va;

  if(argc != 2){
    printf("Usage: uvmlookup <virtual_address>\n");
    exit(1);
  }

  if(parse_hex(argv[1], &va) < 0){
    printf("Invalid virtual address\n");
    exit(1);
  }

  printf("\n===OUC===c1: vmlookup() ===\n");

  if(vmlookup(va) < 0){
    printf("vmlookup failed\n");
    exit(1);
  }

  printf("===OUC===c1: vmlookup() Done ===\n");

  exit(0);
}
