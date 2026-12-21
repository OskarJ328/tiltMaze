#include "input.h"
#include "utils.h"

static button_t buttons[6];

static joystick_t joysticks[1];
static uint16_t joysticks_data[2];

static imu_t imu;

static void input_config(input_t *input){
    input_addButton(input, BUTTON_CONFIRM, BUTTON_UP_GPIO_Port, BUTTON_UP_Pin, GPIO_PIN_RESET);
    input_addButton(input, BUTTON_BACK, BUTTON_DOWN_GPIO_Port, BUTTON_DOWN_Pin, GPIO_PIN_RESET);
    input_addJoystick(input, LEFT_ANALOG, &hadc1);
    // waga akcelerometru w filtrze komplementarnym: 0.02 -> zyroskop 0.98
    input_addImu(input, &hi2c1, GYRO_RANGE_1000DPS, ACCEL_RANGE_4G, 0.02f);
    
    joystick_t *joystick;
    joystick = input_getJoystick(input, LEFT_ANALOG);
    joystick_invertAxis_x(joystick);
}

void input_init(input_t *input){
    input->buttons = buttons;
    input->buttonsCount = ARRAY_SIZE(buttons);

    input->joysticks = joysticks;
    input->joysticksCount = ARRAY_SIZE(joysticks);

    input->imu = &imu;
    input_config(input);
}

void input_addButton(input_t *input, ButtonID id, GPIO_TypeDef *port, uint16_t pin, GPIO_PinState activeState){
    if(id >= input->buttonsCount){
        return;
    }
    button_t button;
    button_init(&button, port, pin, activeState);
    input->buttons[id] = button;
}

button_t *input_getButton(input_t *input, ButtonID id){
    if(id >= input->buttonsCount){
        return NULL;
    }
    return &input->buttons[id];
}

void input_addJoystick(input_t *input, JoystickId id, ADC_HandleTypeDef *hadc){
    if(id >= input->joysticksCount){
        return;
    }
    joystick_t joystick;
    joystick_init(&joystick, hadc, &joysticks_data[id * 2]);
    input->joysticks[id] = joystick;
}

joystick_t *input_getJoystick(input_t *input, JoystickId id){
    if(id >= input->joysticksCount){
        return NULL;
    }
    else{
        return &input->joysticks[id];
    }
}

void input_addImu(input_t *input, I2C_HandleTypeDef *hi2c, mpu_gyroRange_t gyroRange, mpu_accelRange_t accelRange, float complementary_accelWeight){
    imu_init(input->imu, hi2c, gyroRange, accelRange, complementary_accelWeight);
}

imu_t *input_getImu(input_t *input){
    return input->imu;
}

void input_update(input_t *input, uint32_t deltaTime_ms){
    for(uint8_t buttonIdx = 0; buttonIdx < input->buttonsCount; buttonIdx++){
        button_update(&input->buttons[buttonIdx], deltaTime_ms);
    }
    for(uint8_t joystickIdx = 0; joystickIdx < input->joysticksCount; joystickIdx++){
        joystick_update(&input->joysticks[joystickIdx]);
    }
    imu_update(input->imu, deltaTime_ms);
}