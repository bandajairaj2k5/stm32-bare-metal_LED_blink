#include <stdint.h>

// RCC base address
#define RCC_BASE     0x40023800UL
#define RCC_AHB1ENR  (*(volatile uint32_t *)(RCC_BASE + 0x30))

// GPIOC base address
#define GPIOC_BASE   0x40020800UL
#define GPIOC_MODER  (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_ODR    (*(volatile uint32_t *)(GPIOC_BASE + 0x14))

void delay(volatile uint32_t count) {
    while(count--);
}

int main(void) {
    // 1. Enable GPIOC clock
    RCC_AHB1ENR |= (1 << 2);

    // 2. Set PC13 as output (MODER13 = 01)
    GPIOC_MODER &= ~(3 << 26);   // clear bits 27:26
    GPIOC_MODER |=  (1 << 26);   // set bits 27:26 = 01 (output)

    while(1) {
        GPIOC_ODR |=  (1 << 13);  // PC13 HIGH (LED off)
        delay(500000);
        GPIOC_ODR &= ~(1 << 13);  // PC13 LOW  (LED on)
        delay(500000);
    }
}
