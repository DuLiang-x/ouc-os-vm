#include "kernel/types.h"
#include "user/user.h"

int global_var = 123;

int
main(void)
{
  int local_var = 456;

  printf("\n===OUC===c1: address analysis ===\n");
  
  // TODO: c1-1: address analysis:VA\VPN[2]\VPN[1]\VPN[0]\offset
 
  uint64 va = (uint64)&local_var;

  // 解析 Sv39 虚拟地址
  uint64 vpn2 = (va >> 30) & 0x1FF;
  uint64 vpn1 = (va >> 21) & 0x1FF;
  uint64 vpn0 = (va >> 12) & 0x1FF;
  uint64 offset = va & 0xFFF;

  printf("stack address : 0x%lx\n", va);
  printf("VPN[2] : %ld\n", vpn2);
  printf("VPN[1] : %ld\n", vpn1);
  printf("VPN[0] : %ld\n", vpn0);
  printf("offset : 0x%lx\n", offset);


  printf("\n===OUC===c1: address analysis Done ===\n");

  // calling vmprint() to print the current process's page table
  printf("\n===OUC===c1: vmprint() ===\n");
  if(vmprint() < 0){
    printf("vmprint failed\n");
    exit(1);
  }
  printf("\n===OUC===c1: vmprint() Done ===\n");



  exit(0);
}
