
#include "BR_Jaw.h"
#include "main.h"
#define jaw_motor1_id 0
#define jaw_motor2_id 1
#define flip_jaw_motor_id 2

jaw_state_t Jaw_state_t;
jaw_convert_t Jaw_convert_t;
jaw_grab_data_t Jaw_grab_pos_data_t = {0, 0};
jaw_grab_data_t Jaw_grab_cur_data_t = {0, 0};
jaw_flip_data_t Jaw_flip_data_t = {0, 0};

bool is_flip = false;
bool is_jaw_Begin  = false;
float test_data = 0;

 void jaw_disable()            
{
    Zmotor[jaw_motor1_id].Begin  = false;
    Zmotor[jaw_motor2_id].Begin  = false;
    Zmotor[flip_jaw_motor_id].Begin  = false;
    is_jaw_Begin  = false;
}

// Zmotor使能默认位置模式，只有设begin为true时，才能切换模式

 void jaw_enable ()
{  
    Zmotor[jaw_motor1_id].Begin  = true;
    Zmotor[jaw_motor2_id].Begin  = true;  
    Zmotor[flip_jaw_motor_id].Begin  = true;
    is_jaw_Begin  = true;

    //爪子电机设电流模式，翻转电机设位置模式
    // Zmotor[jaw_motor1_id].mode  = Zdrive_Current;
    // Zmotor[jaw_motor2_id].mode  = Zdrive_Current;
    // Zmotor[flip_jaw_motor_id].mode  = Zdrive_Postion;

    //爪子电机与翻转电机均设位置模式
    Zmotor[jaw_motor1_id].mode  = Zdrive_Postion;
    Zmotor[jaw_motor2_id].mode  = Zdrive_Postion;
    Zmotor[flip_jaw_motor_id].mode  = Zdrive_Postion;

    Jaw_convert_t.now_state = Jaw_convert_t.last_state = jaw_State_silence;

}

static void jaw_grab_big()
{
    //电流
    // Zmotor[jaw_motor1_id].valSetNow.current_A = Jaw_grab_cur_data_t.model_1_data;
    // Zmotor[jaw_motor2_id].valSetNow.current_A= Jaw_grab_cur_data_t.model_1_data;
    //位置
    Zmotor[jaw_motor1_id].valSetNow.pos_deg = Jaw_grab_pos_data_t.model_1_data;
    Zmotor[jaw_motor2_id].valSetNow.pos_deg= Jaw_grab_pos_data_t.model_1_data;


}

static void jaw_grab_small()
{
     //电流
    // Zmotor[jaw_motor1_id].valSetNow.current_A = Jaw_grab_cur_data_t.model_2_data;
    // Zmotor[jaw_motor2_id].valSetNow.current_A= Jaw_grab_cur_data_t.model_2_data;
    //位置
    Zmotor[jaw_motor1_id].valSetNow.pos_deg = Jaw_grab_pos_data_t.model_2_data;
    Zmotor[jaw_motor2_id].valSetNow.pos_deg= Jaw_grab_pos_data_t.model_2_data;


}


static void jaw_flip()
{
    if (is_flip == false)
    {
        Zmotor[flip_jaw_motor_id].valSetNow.pos_deg = Jaw_flip_data_t.back_data;
        is_flip = true;
    }
    else
    {
        Zmotor[flip_jaw_motor_id].valSetNow.pos_deg  = Jaw_flip_data_t.front_data;
        is_flip = false;
    }
}

//存块机构测试函数，两个大疆电机旋转方向相反，数值绝对值相同
void save_block_test(float data)
{
    DJmotor[0].valSet.angle_deg = data;
    DJmotor[1].valSet.angle_deg = -data;
}



void jaw_func()
{
    if (is_jaw_Begin  == true)
    {
        if (Jaw_convert_t.now_state != Jaw_convert_t.last_state)
        {
            Jaw_convert_t.last_state = Jaw_convert_t.now_state;
            Jaw_state_t = Jaw_convert_t.now_state;

            switch (Jaw_state_t)
            {
            case jaw_State_grab_big:
                jaw_grab_big();
                break;
            case jaw_State_grab_small:
                jaw_grab_small();
                break;
            case jaw_State_flip_back:
                jaw_flip();
                break;
            case jaw_State_flip_front:
                jaw_flip();
                break;
            default:
                break;
            }
             
        }
        else
            {
                return;
            }
    }
    else
    {
        return;
    }
}

