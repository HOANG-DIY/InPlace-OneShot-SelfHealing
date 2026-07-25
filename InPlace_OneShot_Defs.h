// =============================================================
// TỆP ĐỊNH NGHĨA - In-Place One-Shot Self-Healing System
// HOANG DIY - Kiến trúc tối ưu cho nền tảng ARM
// =============================================================

#ifndef INPLACE_ONESHOT_DEFS_H
#define INPLACE_ONESHOT_DEFS_H

#include <stdint.h>
#include <stdbool.h>

// Địa chỉ cơ sở thanh ghi điều khiển hệ thống
#define SYSTEM_CONTROL_BASE      0xE000E000UL

// Các offset thanh ghi chức năng
#define REG_STATUS_OFFSET        0x00U
#define REG_CHECKSUM_OFFSET      0x04U
#define REG_MASK_OFFSET          0x08U
#define REG_CONTROL_OFFSET       0x0CU

// Giá trị nhận dạng chuẩn xác thực hệ thống
#define SYSTEM_SIGNATURE         0x5AA55AA5UL

// Cấu trúc trạng thái khối tự chữa lành
typedef struct {
    volatile uint32_t status;
    volatile uint32_t checksum;
    volatile uint32_t mask;
    volatile uint32_t control;
} SelfHealing_RegsType;

// Con trỏ trỏ đến vùng thanh ghi điều khiển
#define SELF_HEALING_REGS  ((SelfHealing_RegsType*)SYSTEM_CONTROL_BASE)

// Khai báo nguyên mẫu hàm
void InPlace_OneShot_SelfHealing(void);
void System_Init(void);

#endif // INPLACE_ONESHOT_DEFS_H
