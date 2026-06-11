//
// Created by god on 2026/6/10.
#include "stdio.h"
#include "main.h"

uint32_t ComputerClk(int16_t angle)
{
    int32_t pulse;
    pulse = angle*100;
    if (pulse < 0) pulse = -pulse;
    return (uint32_t)pulse;
}