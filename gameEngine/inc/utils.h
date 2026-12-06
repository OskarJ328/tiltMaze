#pragma once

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