#ifndef POST_PROC_TOOLS_H
#define POST_PROC_TOOLS_H

/**
 * @brief exp(x).
 */
float exp_fast_float(float x);

/**
 * @brief `sigmoid(x) = (1 / (1 + exp_fast_float(-x)))`.
 */
float sigmoid_float(float x);

/**
 * @brief (float)(x * x).
 */
float square_float(float x);

/**
 * @brief Get widths or heights of two boxes inter.
 */
float yolo_get_inter(float a1, float a2, float b1, float b2);

/**
 * @brief Convert xywh to xyxy.
 */
void yolo_xywh2xyxy(float* xyxy, float x, float y, float w, float h);

/**
 * @brief Limit xyxy with input height and width.
 */
void yolo_xyxy_clip(float* xyxy, unsigned int height, unsigned int width);

#endif
