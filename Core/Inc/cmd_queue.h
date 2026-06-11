//
// Created by god on 2026/6/11.
//

#ifndef ZDT_MOT_CMD_QUEUE_H
#define ZDT_MOT_CMD_QUEUE_H
#include "stdint.h"
#include "stdbool.h"
#define CMD_MAX_LEN       16//单条命令最大的字节数
#define QUEUE_SIZE         8//命令缓存区可存最多命令数
#define REPLY_MAX_LEN    64//单条回复最大字节数
#define REPLY_QUEUE_SIZE 8 //回复缓存区最多可储存回复数


//电机的原始命令
typedef struct
{
    uint8_t data[CMD_MAX_LEN];
    uint8_t len;
} MotorCmd;
//命令环型队列
typedef struct
{
    MotorCmd cmds[QUEUE_SIZE];
    volatile uint8_t head;
    volatile uint8_t tail;
    volatile uint8_t count;
} CmdQueue;
//电机回复数据
typedef struct {
    uint8_t data[REPLY_MAX_LEN];
    uint8_t len;
} MotorReply;
//回复环形队列
typedef struct {
    MotorReply replies[REPLY_QUEUE_SIZE];
    volatile uint8_t head;
    volatile uint8_t tail;
    volatile uint8_t count;
} ReplyQueue;


//初始化队列
void CmdQueue_Init(CmdQueue *q);
//判断当前队列是否为空
bool CmdQueue_IsEmpty(CmdQueue *q);
//判断当前队列是否已满
bool CmdQueue_IsFull(CmdQueue *q);
//获取当前队列中存在的命令数
uint8_t CmdQueue_GetCount(CmdQueue *q);
//将一条命令存入队列当中
bool CmdQueue_Push(CmdQueue *q,uint8_t *data, uint8_t len);
//从队列中取出命令
bool CmdQueue_Pop(CmdQueue *q,MotorCmd *cmd);
#endif //ZDT_MOT_CMD_QUEUE_H
