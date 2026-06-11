//
// Created by god on 2026/6/8.
//
#include "gpio.h"
#include "stdio.h"
#include "stdbool.h"
#include "usart.h"
#include "cmd_queue.h"
void Emm_V5_Vel_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, bool snF)
{
    static uint8_t cmd[16] = {0};

    // 装载命令
    cmd[0] =  addr;                       // 地址
    cmd[1] =  0xF6;                       // 功能码
    cmd[2] =  dir;                        // 方向
    cmd[3] =  (uint8_t)(vel >> 8);        // 速度(RPM)高8位字节
    cmd[4] =  (uint8_t)(vel >> 0);        // 速度(RPM)低8位字节
    cmd[5] =  acc;                        // 加速度，注意：0是直接启动
    cmd[6] =  snF;                        // 多机同步运动标志
    cmd[7] =  0x6B;                       // 校验字节

    // 发送命令
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)cmd, 8);
}
void Emm_V5_Origin_Set_O(uint8_t addr, bool svF)
{
    static uint8_t cmd[16] = {0};

    // 装载命令
    cmd[0] =  addr;                       // 地址
    cmd[1] =  0x93;                       // 功能码
    cmd[2] =  0x88;                       // 辅助码
    cmd[3] =  svF;                        // 是否存储标志，false为不存储，true为存储
    cmd[4] =  0x6B;                       // 校验字节

    // 发送命令
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)cmd, 5);
}
//获取当前电机的实时位置
void Emm_V5_GetNowPostion(uint8_t addr)
{
    static uint8_t cmd[16] = {0};
    cmd[0] =  addr;
    cmd[1] =  0x36;
    cmd[2] =  0x6B;
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)cmd, 3);
}
//********************梯型曲线位置模式*****************************
// addr：电机地址
// dir：电机方向
// Vacc：加速加速度
// Dacc：减速加速度
// vel：最大速度
// clk：脉冲数
// raF：false是相对运动，ture是绝对运动
// snF：多机同步运动标志，false是u不启动，true为启动
void Mot_57_trapezoidal_position(uint8_t addr,uint8_t dir,uint8_t acc,uint16_t vel,uint32_t clk,bool raF,bool snF)
{
static uint8_t cmd[16] = {0};
    cmd[0] =  addr;
    cmd[1] =  0xFD;
    cmd[2] =  dir;
    cmd[3] =  acc;
    cmd[4] =  (uint8_t)(vel >> 8);
    cmd[5] =  (uint8_t)vel;
    cmd[6] =  (uint8_t)(clk >> 24);
    cmd[7] =  (uint8_t)(clk >> 16);
    cmd[8] =  (uint8_t)(clk >> 8);
    cmd[9] =  (uint8_t)clk;
    cmd[10] =  raF;
    cmd[11] = snF;
    cmd[12] =  0x6B;
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)cmd, 13);
}
//******************修改细分****************
//addr地址
//step细分数
void Mot_57_Modifysubdivision(uint8_t addr,uint8_t step)
{
    static uint8_t cmd[16] = {0};
    cmd[0] = addr;
    cmd[1] = 0x84;
    cmd[2] = 0x8A;
    cmd[3] = 01;
    cmd[4] = step;
    cmd[5] = 0x6B;
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)cmd, 6);
}





















