#pragma once

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0])) 

static inline float clampf(float val, float min, float max){
    if(val < min){
        return min;
    }
    if(val > max){
        return max;
    }
    return val;
}