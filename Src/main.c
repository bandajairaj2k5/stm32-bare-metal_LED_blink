#include <stdint.h>

/* RM0383: RCC base and AHB1 peripheral clock enable register (RCC_AHB1ENR) */
#define RCC_BASE             0x40023800UL
#define RCC_AHB1ENR          (*(volatile uint32_t *)(RCC_BASE + 0x30UL))
#define RCC_AHB1ENR_GPIOCEN  (1UL << 2)

/* RM0383: GPIOC base and mode/output registers (GPIOC_MODER, GPIOC_ODR) */
#define GPIOC_BASE           0x40020800UL
#define GPIOC_MODER          (*(volatile uint32_t *)(GPIOC_BASE + 0x00UL))
#define GPIOC_ODR            (*(volatile uint32_t *)(GPIOC_BASE + 0x14UL))
#define GPIO_MODER_PC13_MASK (3UL << 26)
#define GPIO_MODER_PC13_OUT  (1UL << 26)
#define GPIO_ODR_PC13        (1UL << 13)

#define BLINK_DELAY_COUNT    500000UL

void delay(volatile uint32_t count)
{
    while (count--)
    {
    }
}

int main(void)
{
    /* 1. Enable GPIOC clock (RM0383: RCC_AHB1ENR) */
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    /* 2. Set PC13 as output (RM0383: GPIOC_MODER, MODER13 = 01) */
    GPIOC_MODER &= ~GPIO_MODER_PC13_MASK; /* clear bits 27:26 */
    GPIOC_MODER |= GPIO_MODER_PC13_OUT;   /* set bits 27:26 = 01 (output) */

    while (1)
    {
        GPIOC_ODR |= GPIO_ODR_PC13;       /* PC13 HIGH (LED off) (RM0383: GPIOC_ODR) */
        delay(BLINK_DELAY_COUNT);
        GPIOC_ODR &= ~GPIO_ODR_PC13;      /* PC13 LOW  (LED on)  (RM0383: GPIOC_ODR) */
        delay(BLINK_DELAY_COUNT);
    }
}
