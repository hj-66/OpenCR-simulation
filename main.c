#ifndef SRC_MAIN_H_
#define SRC_MAIN_H_
#endif

void init_setting() { // LED 연결을 위한 기본 설정
	// PB 8 (ARD_D15)		= 1번 초록불 / 좌회전 불
	// PB 7 (ARD_D14)		= 1번 주황불

	// PA 9 (ARD_D13) 	=	2번 초록불	/ 좌회전 불
	// PB 14 (ARD_D12)	=	2번 주황불

	// PB 15 (ARD_D11)	= 3번 초록불 / 좌회전 불
	// PB 9 (ARD_D10)		=	3번 주황불

	// PA 3 (ARD_D9) 		=	4번 초록불 / 좌회전 불
	// PA 2 (ARD_D6) 		=	4번 주황불

	// PG 7 (ARD_D4) 		=	버튼 (기차가 올때 누름)

	// 빨간불 = not (초록불 or 주황불) 으로 진행


	// PB 7,8,9,14,15 setting
	*(volatile unsigned int*)(0x40020400U) |= 0x50054000U; // output mode
	*(volatile unsigned int*)(0x40020408U) |= 0xF00FC000U; // very high speed
	*(volatile unsigned int*)(0x4002040CU) |= 0x50054000U; // pull up

	// PA 2,3,9 setting
	*(volatile unsigned int*)(0x40020000U) |= 0x00040050U; // output mode
	*(volatile unsigned int*)(0x40020008U) |= 0x000600F0U; // very high speed
	*(volatile unsigned int*)(0x4002000CU) |= 0x00040050U; // pull up
}

void int_setting() { // PG 7과 연결된 버튼을 누르면 인터럽트가 발생하도록 설정 (EXTI7)
	// PG 7 (button) 세팅
	*(volatile unsigned int*)(0x40021800U) &= -(0x0000A000U); // input mode
	*(volatile unsigned int*)(0x4002180CU) &= -(0x0000A000U); // no pull

  // SYSCFG Clock 활성화
  *(volatile unsigned int*)(0x40023800 | 0x44) |= (1 << 14); // RCC_APB2ENR
  // EXTI7를 PG7와 연결
  *(volatile unsigned int*)(0x40013800 | 0x0C) &= ~(0xF << 12); // SYSCFG_EXTICR4
  *(volatile unsigned int*)(0x40013800 | 0x0C) |= (6 << 12);    // SYSCFG_EXTICR4
  // EXTI7를 인터럽트 line 활성화
  *(volatile unsigned int*)(0x40013C00 | 0x00) |= (1 << 7); // EXTI_IMR
  // EXTI7 Falling Edge 설정
  *(volatile unsigned int*)(0x40013C00 | 0x0C) |= (1 << 7); // EXTI_FTSR
  // NVIC 설정 (IRQ = 23)
  *(volatile unsigned int*)(0xE000E100 + (23 / 32) * 4) = (1 << (23 % 32)); // EXTI15_10_IRQn = 40, NVIC ISER
}

int main(void) {
  bspInit(); // hwInit()으로 대체 가능

	// GPIO A, B, G setting
	*(volatile unsigned int*)(0x40023830U) |= 0x00000043U;

  init_setting();

	int_setting();

  // Main loop
  while (1) {
		LED1_on();
		LED2_on();
		LED3_on();
		LED4_on();
  }
}


void EXTI9_5_IRQHandler(void) {
    // 인터럽트 7번이 트리거됐는지 확인
    if (*(volatile unsigned int*)(0x40013C00 | 0x14) & (1 << 7)) { // EXTI_PR

    	*(volatile unsigned int*)(0x40013C00 | 0x14) |= (1 << 7); // EXTI_PR

    	*(volatile unsigned int*)(0x40020418U) |= 0x81004280U; // PB 7,9,14 reset - LED 1,2,3 주황불 on / PB 8, PB 15 set - LED 1,3 주황불 on
    	*(volatile unsigned int*)(0x40020018U) |= 0x02080004U; // PA 2 reset - LED 4 주황불 on / PA 9, 3 set - LED 2,4 주황불 on

    	for (volatile unsigned int i = 0; i < 36000000 * 4; i++);

    	// 켰던 주황불을 모두 끔
    	*(volatile unsigned int*)(0x40020418U) |= 0x42800000U;
    	*(volatile unsigned int*)(0x40020018U) |= 0x00040000U;
    }
}

void LED1_on() {
	*(volatile unsigned int*)(0x40020418U) |= 0x00000100U; // PB 8 reset
	for (volatile unsigned int i = 0; i < 36000000 * 4; i++);
	*(volatile unsigned int*)(0x40020418U) |= 0x01000080U; // PB 7 reset, PB 8 set
	for (volatile unsigned int i = 0; i < 36000000; i++);
	*(volatile unsigned int*)(0x40020418U) |= 0x00800000U; // PB 7 set
}

void LED2_on() {
	*(volatile unsigned int*)(0x40020018U) |= 0x00000200U; // PA 9 reset
	for (volatile unsigned int i = 0; i < 36000000 * 4; i++);
	*(volatile unsigned int*)(0x40020418U) |= 0x00004000U; // PB 14 reset
	*(volatile unsigned int*)(0x40020018U) |= 0x02000000U; // PA 9 set
	for (volatile unsigned int i = 0; i < 36000000; i++);
	*(volatile unsigned int*)(0x40020418U) |= 0x40000000U; // PB 14 set
}

void LED3_on() {
	*(volatile unsigned int*)(0x40020418U) |= 0x00008000U; // PB 15 reset
	for (volatile unsigned int i = 0; i < 36000000 * 4; i++);
	*(volatile unsigned int*)(0x40020418U) |= 0x80000200U; // PB 9 reset, PB 15 set
	for (volatile unsigned int i = 0; i < 36000000; i++);
	*(volatile unsigned int*)(0x40020418U) |= 0x02000000U; // PB 9 set
}

void LED4_on() {
	*(volatile unsigned int*)(0x40020018U) |= 0x00000008U; // PA 3 reset
	for (volatile unsigned int i = 0; i < 36000000 * 4; i++);
	*(volatile unsigned int*)(0x40020018U) |= 0x00080004U; // PA 2 reset
	for (volatile unsigned int i = 0; i < 36000000; i++);
	*(volatile unsigned int*)(0x40020018U) |= 0x00040000U; // PA 2 set
}
