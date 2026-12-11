#pragma once

#include <stdint.h>
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0])) 

static inline int clamp(int val, int min, int max){
    if(val < min){
        return min;
    }
    if(val > max){
        return max;
    }
    return val;
}

static inline int32_t clamp_i32(int32_t val, int32_t min, int32_t max){
    if(val < min){
        return min;
    }
    if(val > max){
        return max;
    }
    return val;
}

static inline int16_t clamp_i16(int16_t val, int16_t min, int16_t max){
    if(val < min){
        return min;
    }
    if(val > max){
        return max;
    }
    return val;
}

static inline float clampf(float val, float min, float max){
    if(val < min){
        return min;
    }
    if(val > max){
        return max;
    }
    return val;
}

static inline int floatToInt(float val){
    if(val > 0.0f){
        return (int)(val + 0.5f);
    }
    if(val < 0.0f){
        return (int)(val - 0.5f);
    }
    return 0;
}

