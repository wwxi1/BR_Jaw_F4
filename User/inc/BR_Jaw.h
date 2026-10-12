#ifndef BR_JAW_H 
#define BR_JAW_H

#include <stdint.h>
#include <stdbool.h>
#include "DJmotor.h"

// 爪子状态结构体
typedef enum
{
    jaw_State_silence = 0,
    jaw_State_grab_big,
    jaw_State_grab_small,
    jaw_State_flip_front,
    jaw_State_flip_back,
    jaw_STATE_NUM, // 状态总数，放最后
} jaw_state_t;

// 爪子状态切换与超时记录结构体

typedef struct
{
    uint8_t now_state;
    uint8_t last_state;
} jaw_convert_t;

// 爪子抓取电机数据结构体
typedef struct
{
    float model_1_data;
    float model_2_data;
} jaw_grab_data_t;

// 爪子翻转电机数据结构体
typedef struct
{
    float front_data;
    float back_data;
} jaw_flip_data_t;

extern jaw_convert_t Jaw_convert_t;
extern bool is_flip ;
extern float test_data ;


void jaw_disable();
void jaw_enable();
void jaw_func();

void save_block_test(float data);



#endif

