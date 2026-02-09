/*
 * TickDelay.cpp
 *
 *  Created on: 2020年8月12日
 *      Author: MSI-PC
 */

#include <TickDelay.h>
#include <Arduino.h>

extern uint32_t SystemCoreClock;

extern "C"{

//仿原子延时，不进入systic中断
//void tick_delay_us(uint32_t nus)
//{
//	u32 temp;
//	SysTick->LOAD = nus * (SystemCoreClock / uwTickFreq);
//	SysTick->VAL=0X00;//清空计数器
//	SysTick->CTRL=0X01;//使能，减到零是无动作，采用外部时钟源
//	do{
//		temp=SysTick->CTRL;//读取当前倒计数值
//	}while((temp&0x01)&&(!(temp&(1<<16))));//等待时间到达
//	SysTick->CTRL=0x00; //关闭计数器
//	SysTick->VAL =0X00; //清空计数器
//}

void tick_delay_ms(uint16_t nms)
{
//	uint32_t temp;
//	SysTick->LOAD = nms * (SystemCoreClock / (1000U / uwTickFreq)) ;
//	SysTick->VAL=0X00;//清空计数器
//	SysTick->CTRL=0X01;//使能，减到零是无动作，采用外部时钟源
//	do{
//		temp=SysTick->CTRL;//读取当前倒计数值
//	}while((temp&0x01)&&(!(temp&(1<<16))));//等待时间到达
//	SysTick->CTRL=0x00; //关闭计数器
//	SysTick->VAL =0X00; //清空计数器
//	}

    uint32_t halfTickLoad = SysTick->LOAD / 2;
    do{
    	while(SysTick->VAL <= halfTickLoad);
    	while(SysTick->VAL > halfTickLoad);
    }while(--nms);
}

}
