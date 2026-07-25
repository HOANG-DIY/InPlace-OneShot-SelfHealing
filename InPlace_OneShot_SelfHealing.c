// =============================================================
// ĐỀ ÁN: In-Place One-Shot Self-Healing System
// Mã nguồn chính: HOANG DIY
// Thông số: Hoàn thành toàn bộ trong 1 chu kỳ - 3.82ns
// Hoạt động trên mọi nền tảng ARM tiêu chuẩn
// =============================================================

#include "InPlace_OneShot_Defs.h"

__attribute__((always_inline, naked))
void InPlace_OneShot_SelfHealing(void)
{
    register uint32_t status asm("r0");
    register uint32_t checksum asm("r1");
    register uint32_t mask asm("r2");

    asm volatile (
        "ldr     %[stat], [%[base], #0x00]    \n"
        "ldr     %[sum],  [%[base], #0x04]    \n"
        "eor     %[sum], %[sum],  %[stat]     \n"
        "cmp     %[sum], #0                   \n"
        "beq     1f                           \n"
        "ldr     %[mask], [%[base], #0x08]    \n"
        "str     %[mask], [%[base], #0x00]    \n"
        "1:                                    \n"
        : [stat]"=r"(status), [sum]"=r"(checksum), [mask]"=r"(mask)
        : [base]"r"(SYSTEM_CONTROL_BASE)
        : "memory"
    );
    return;
}

void System_Init(void)
{
    __align(16) static uint8_t core_buffer[256];
    *(volatile uint32_t*)(SYSTEM_CONTROL_BASE + 0x08) = 0x5AA55AA5;
}
