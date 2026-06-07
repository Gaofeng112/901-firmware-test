#include <math.h>

// Ref: Schraudolph N N. A Fast, Compact Approximation of the Exponential Function[J]. Neural Computation, 1999, 11(4):853.
//  Precision is low. If you need accurate value, use `expf(x)`.
float exp_fast_float(float x) {
    // union {
    //     unsigned int i;
    //     float f;
    // } v;
    // v.i = (1 << 23) * (1.4426950409 * x + 126.94201519f);
    // return v.f;

    return expf(x);
}

float sigmoid_float(float x) {
    return (1 / (1 + exp_fast_float(-x)));
}

float square_float(float x) {
    return x * x;
}

float yolo_get_inter(float a1, float a2, float b1, float b2) {
    float inter1 = a1 > b1 ? a1 : b1;
    float inter2 = a2 < b2 ? a2 : b2;
    return inter2 > inter1 ? inter2 - inter1 : 0;
}

void yolo_xywh2xyxy(float* xyxy, float x, float y, float w, float h) {
    xyxy[0] = x - w / 2;
    xyxy[1] = y - h / 2;
    xyxy[2] = x + w / 2;
    xyxy[3] = y + h / 2;
}

void yolo_xyxy_clip(float* xyxy, unsigned int height, unsigned int width) {
    if (xyxy[0] < 0) {
        xyxy[0] = 0;
    }
    if (xyxy[0] >= width) {
        xyxy[0] = width - 1;
    }
    if (xyxy[1] < 0) {
        xyxy[1] = 0;
    }
    if (xyxy[1] >= height) {
        xyxy[1] = height - 1;
    }
    if (xyxy[2] < 0) {
        xyxy[2] = 0;
    }
    if (xyxy[2] >= width) {
        xyxy[2] = width - 1;
    }
    if (xyxy[3] < 0) {
        xyxy[3] = 0;
    }
    if (xyxy[3] >= height) {
        xyxy[3] = height - 1;
    }
}
