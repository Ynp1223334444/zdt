//
// Created by god on 2026/6/11.
//
#include "cmd_queue.h"
#include "string.h"
#include "stdbool.h"
//初始化命令队列
void CmdQueue_Init(CmdQueue *q)
{
    q->head  = 0;
    q->tail  = 0;
    q->count = 0;
    memset(q->cmds, 0, sizeof(q->cmds));
}
//判断当前命令队列是否为空
bool CmdQueue_IsEmpty(CmdQueue *q)
{
    return (q->head == q->tail);
}
//判断当前命令队列是否已满
bool CmdQueue_IsFull(CmdQueue *q)
{
    return q->count >= QUEUE_SIZE;
}
//获取当前命令队列中存在的命令数
uint8_t CmdQueue_GetCount(CmdQueue *q)
{
    return q->count;
}
//将一条命令存入队列当中
bool CmdQueue_Push(CmdQueue *q,uint8_t *data, uint8_t len)
{
    //判断当前队列是否为满
    if (CmdQueue_IsFull(q))
    {
        return false;
    }
    //复制命令内容进槽位
    memcpy(q->cmds[q->head].data,data,len);
    q->cmds[q->head].len = len;
    q->head = (q->head + 1) % QUEUE_SIZE;
    q->count++;
    return true;
}
//从队列中取出命令
bool CmdQueue_Pop(CmdQueue *q,MotorCmd *cmd)
{
    if (CmdQueue_IsEmpty(q))
    {
        return false;
    }
    memcpy(cmd->data, q->cmds[q->tail].data, q->cmds[q->tail].len);
    cmd->len = q->cmds[q->tail].len;
    q->tail = (q->tail + 1) % QUEUE_SIZE;
    q->count--;
    return true;
}
//初始化回复队列
void ReplyQueue_Init(ReplyQueue *q)
{
    q->head  = 0;
    q->tail  = 0;
    q->count = 0;
    memset(q->replies, 0, sizeof(q->replies));
}
//回复队列是否为空
bool ReplyQueue_IsEmpty(ReplyQueue *q)
{
    return q->count == 0;
}
//回复队列是否满
bool ReplyQueue_IsFull(ReplyQueue *q)
{
    return q->count >= REPLY_QUEUE_SIZE;
}
//查看回复队列数据数
uint8_t ReplyQueue_Count(ReplyQueue *q)
{
    return q->count;
}
//将电机回复放入队列当中
bool ReplyQueue_Push(ReplyQueue *q, uint8_t *data, uint8_t len)
{
    if (ReplyQueue_IsFull(q)) {
        return false;
    }

    memcpy(q->replies[q->head].data, data, len);
    q->replies[q->head].len = len;

    q->head = (q->head + 1) % REPLY_QUEUE_SIZE;
    q->count++;

    return true;
}
//将回复队列的数据取出
bool ReplyQueue_Pop(ReplyQueue *q, MotorReply *reply)
{
    if (ReplyQueue_IsEmpty(q)) {
        return false;
    }

    memcpy(reply->data, q->replies[q->tail].data, q->replies[q->tail].len);
    reply->len = q->replies[q->tail].len;

    q->tail = (q->tail + 1) % REPLY_QUEUE_SIZE;
    q->count--;

    return true;
}














