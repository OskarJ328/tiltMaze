#include "imu.h"
#include "math.h"

#define IMU_PI_F 3.14159265f
#define IMU_RAD_TO_DEG (180.0f / IMU_PI_F)
#define IMU_DEG_TO_RAD (IMU_PI_F / 180.0f)

// odkomentowac (lub zdefiniowac w CMake), aby wypisywac katy przez UART w kazdej klatce.
// Wypisywanie jest blokujace i spowalnia petle glowna o kilka ms na klatke.
//#define IMU_DEBUG

#ifdef IMU_DEBUG
#include "debug.h"
#include "my_uart.h"
#define IMU_DEBUG_PRINTF(...) my_uart_printf(&debugUart, __VA_ARGS__)
#else
#define IMU_DEBUG_PRINTF(...) ((void)0)
#endif

static float convertDegToRad(float deg){
    return deg * IMU_DEG_TO_RAD;
}

// kat pochylenia wyznaczony wylacznie z akcelerometru (wektora grawitacji)
static float imu_accelPitch_deg(imu_t *imu){
    float numerator = -imu->accel_g.x;
    float denominator = sqrtf(imu->accel_g.y * imu->accel_g.y + imu->accel_g.z * imu->accel_g.z);
    return atan2f(numerator, denominator) * IMU_RAD_TO_DEG;
}

static float imu_accelRoll_deg(imu_t *imu){
    float numerator = imu->accel_g.y;
    float denominator = sqrtf(imu->accel_g.x * imu->accel_g.x + imu->accel_g.z * imu->accel_g.z);
    return atan2f(numerator, denominator) * IMU_RAD_TO_DEG;
}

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

    // Filtr opiera sie glownie na zyroskopie, wiec bez tego katy startowalyby od 0
    // i dochodzily do rzeczywistej orientacji przez ok. pol sekundy.
    // Orientacje poczatkowa wyznaczamy wiec z samego akcelerometru.
    mpu_getAccel(&imu->mpu, &imu->accel_g.x, &imu->accel_g.y, &imu->accel_g.z);
    imu->orientation_deg.pitch = imu_accelPitch_deg(imu);
    imu->orientation_deg.roll  = imu_accelRoll_deg(imu);
    imu->orientation_rad.pitch = convertDegToRad(imu->orientation_deg.pitch);
    imu->orientation_rad.roll  = convertDegToRad(imu->orientation_deg.roll);
    return true;
}

/*
Filtr komplementarny:
- zyroskop (calkowanie predkosci katowej) - dokladny krotkoterminowo, ale dryfuje,
- akcelerometr - stabilny dlugoterminowo, ale zaszumiony i czuly na przyspieszenia konsoli.
Duza waga zyroskopu (np. 0.98) daje gladki sygnal, a mala waga akcelerometru (0.02) koryguje dryf.
*/
static float complementary_countAngle(imu_t *imu, float prevFilteredAngle, float accel_angleDeg, float gyroRate, float dt_s){
    float newFilteredAngle = imu->complementary_gyroWeight * (prevFilteredAngle + (gyroRate * dt_s)) + imu->complementary_accelWeight * accel_angleDeg;

    return newFilteredAngle;
}

static void imu_countPitch_deg(imu_t *imu, float dt_s){
    imu->orientation_deg.pitch = complementary_countAngle(imu, imu->orientation_deg.pitch, imu_accelPitch_deg(imu), imu->gyro_deg_s.y, dt_s);
    IMU_DEBUG_PRINTF("imu: pitch = %.02f deg\n", imu->orientation_deg.pitch);
}

static void imu_countRoll_deg(imu_t *imu, float dt_s){
    imu->orientation_deg.roll = complementary_countAngle(imu, imu->orientation_deg.roll, imu_accelRoll_deg(imu), imu->gyro_deg_s.x, dt_s);
    IMU_DEBUG_PRINTF("imu: roll = %.02f deg\n", imu->orientation_deg.roll);
}

static void imu_countYaw_deg(imu_t *imu, float dt_s){
    imu->orientation_deg.yaw = imu->gyro_deg_s.z * dt_s;
    IMU_DEBUG_PRINTF("imu: yaw = %.02f deg\n", imu->orientation_deg.yaw);
}

static void imu_countPitch_rad(imu_t *imu){
    imu->orientation_rad.pitch = convertDegToRad(imu->orientation_deg.pitch);
    IMU_DEBUG_PRINTF("imu: pitch = %.02f rad\n", imu->orientation_rad.pitch);
}

static void imu_countRoll_rad(imu_t *imu){
    imu->orientation_rad.roll = convertDegToRad(imu->orientation_deg.roll);
    IMU_DEBUG_PRINTF("imu: roll = %.02f rad\n", imu->orientation_rad.roll);
}

static void imu_countYaw_rad(imu_t *imu){
    imu->orientation_rad.yaw = convertDegToRad(imu->orientation_deg.yaw);
    IMU_DEBUG_PRINTF("imu: yaw = %.02f rad\n", imu->orientation_rad.yaw);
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
