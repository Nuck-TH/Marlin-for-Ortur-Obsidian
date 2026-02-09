/*
 * TickDelay.h
 *
 *  Created on: 2020年8月12日
 *      Author: MSI-PC
 */

#ifndef MARLINUI_TICKDELAY_H_
#define MARLINUI_TICKDELAY_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C"{
#endif

//利用系统滴答去精确延时
//NOTE:只能在全局中断都关闭后使用

//void tick_delay_us(uint32_t nus);
void tick_delay_ms(uint16_t nms);

#ifdef __cplusplus
}
#endif

#endif /* MARLINUI_TICKDELAY_H_ */
