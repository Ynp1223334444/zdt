//
// Created by god on 2026/6/8.
//

#ifndef ZDT_MOT_MOT_H
#define ZDT_MOT_MOT_H
#include "stdbool.h"
#include "usart.h"
#include "cmd_queue.h"
//枚举类型
typedef enum
{
    MOT_IDLE = 0,
    MOT_BUSY,
}MotTxState;
void Emm_V5_Vel_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, bool snF);
void Emm_V5_Origin_Set_O(uint8_t addr, bool svF);
void Mot_57_Modifysubdivision(uint8_t addr,uint8_t step);
void Mot_57_trapezoidal_position(uint8_t addr,uint8_t dir,uint8_t acc,uint16_t vel,uint32_t clk,bool raF,bool snF);

#endif //ZDT_MOT_MOT_H
