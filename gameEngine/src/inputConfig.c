#include "inputConfig.h"
#include "input.h"


void inputConfig_init(input_t *input){
    input_addButton(input, BUTTON_CONFIRM, BUTTON_UP_GPIO_Port, BUTTON_UP_Pin, GPIO_PIN_RESET);
    input_addButton(input, BUTTON_BACK, BUTTON_DOWN_GPIO_Port, BUTTON_DOWN_Pin, GPIO_PIN_RESET);
    input_addJoystick(input, LEFT_ANALOG, &hadc1);
    input_addImu(input, &hi2c1, GYRO_RANGE_1000DPS, ACCEL_RANGE_4G, 0.95f);
}