#include "imu.h"
#include "math.h"
#include "debug.h"
#include "my_uart.h"

bool imu_init(imu_t *imu, I2C_HandleTypeDef *hi2c, mpu_gyroRange_t gyroRange, mpu_accelRange_t accelRange, float complementary_accelWeight){
    imu->accel_g.x = 0;
    imu->accel_g.y = 0;
    imu->accel_g.z = 0;
    imu->gyro_deg_s.x = 0;
    imu->gyro_deg_s.y = 0;
    imu->gyro_deg_s.z = 0;
    imu->orientation_deg.pitch = 0;
    imu->orientation_deg.yaw = 0;
    imu->orientation_deg.roll = 0;
    imu->orientation_rad.pitch = 0;
    imu->orientation_rad.roll = 0;
    imu->orientation_rad.yaw = 0;
    
    imu->complementary_accelWeight = complementary_accelWeight;
    imu->complementary_gyroWeight = 1.00f - complementary_accelWeight;


    mpu_init(&imu->mpu, hi2c, gyroRange, accelRange);
    if(!mpu_whoAmI(&imu->mpu)){
        return false;
    }
    mpu_countGyroOffset(&imu->mpu);
    return true;
}

static float convertDegToRad(float deg){
    return deg * 3.14 / 180; 
}

static float complementary_countAngle(imu_t *imu, float prevFilteredAngle, float accelNumerator, float accelDenominator, float gyroRate, float dt_s){
    float accel_angleDeg = atan2f(accelNumerator, accelDenominator) * (180.0f / 3.141592f);

    float newFilteredAngle = imu->complementary_gyroWeight * (prevFilteredAngle + (gyroRate * dt_s)) + imu->complementary_accelWeight * accel_angleDeg; 

    return newFilteredAngle;
}

static void imu_countPitch_deg(imu_t *imu, float dt_s){
    float numerator = -imu->accel_g.x;
    float denominator = sqrtf(imu->accel_g.y * imu->accel_g.y + imu->accel_g.z * imu->accel_g.z);
    imu->orientation_deg.pitch = complementary_countAngle(imu, imu->orientation_deg.pitch, numerator, denominator, imu->gyro_deg_s.y, dt_s);
    my_uart_printf(&debugUart, "imu: pitch = %.02f deg\n", imu->orientation_deg.pitch);
}

static void imu_countRoll_deg(imu_t *imu, float dt_s){
    float numerator = imu->accel_g.y;
    float denominator = sqrtf(imu->accel_g.x * imu->accel_g.x + imu->accel_g.z + imu->accel_g.z);
    imu->orientation_deg.roll = complementary_countAngle(imu, imu->orientation_deg.roll, numerator, denominator, imu->gyro_deg_s.x, dt_s);
    my_uart_printf(&debugUart, "imu: roll = %.02f deg\n", imu->orientation_deg.roll);
}

static void imu_countYaw_deg(imu_t *imu, float dt_s){
    imu->orientation_deg.yaw = imu->gyro_deg_s.z * dt_s;
    my_uart_printf(&debugUart, "imu: yaw = %.02f deg\n", imu->orientation_deg.yaw);
}

static void imu_countPitch_rad(imu_t *imu){
    imu->orientation_rad.pitch = convertDegToRad(imu->orientation_deg.pitch);
    my_uart_printf(&debugUart, "imu: pitch = %.02f rad\n", imu->orientation_rad.pitch);
}

static void imu_countRoll_rad(imu_t *imu){
    imu->orientation_rad.roll = convertDegToRad(imu->orientation_deg.roll);
    my_uart_printf(&debugUart, "imu: roll = %.02f rad\n", imu->orientation_rad.roll);
}

static void imu_countYaw_rad(imu_t *imu){
    imu->orientation_rad.yaw = convertDegToRad(imu->orientation_deg.yaw);
    my_uart_printf(&debugUart, "imu: yaw = %.02f rad\n", imu->orientation_rad.yaw);
}

void imu_update(imu_t *imu, uint32_t deltaTime_ms){
    mpu_getAccel(&imu->mpu, &imu->accel_g.x, &imu->accel_g.y, &imu->accel_g.z);
    mpu_getGyro(&imu->mpu, &imu->gyro_deg_s.x, &imu->gyro_deg_s.y, &imu->gyro_deg_s.z);
    
    float dt_s = (float)deltaTime_ms / 1000.0f;
    imu_countPitch_deg(imu, dt_s);
    imu_countPitch_rad(imu);
    imu_countRoll_deg(imu, dt_s);
    imu_countRoll_rad(imu);

}

floatVector3_t imu_getAccel(imu_t *imu){
    return imu->accel_g;
}
floatVector3_t imu_getGyro(imu_t *imu){
    return imu->gyro_deg_s;
}
orientation_t imu_getOrientation_deg(imu_t *imu){
    return imu->orientation_deg;
}

orientation_t imu_getOrientation_rad(imu_t *imu){
    return imu->orientation_rad;
}