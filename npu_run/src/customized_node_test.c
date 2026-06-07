#include <math.h>

#include "bm3883yarab.h"
#include "npu.h"

#define CUSTOM_LAYERNORM_OPCODE 10004

typedef struct CUSTOM_LAYERNORM_PARAM {
    long long axis;
    float epsilon;
    unsigned int has_scale;
    unsigned int has_bias;
} CUSTOM_LAYERNORM_PARAM;

static void custom_layernorm_get_param(CUSTOM_LAYERNORM_PARAM *param) {
    param->axis = *(long long *)npu_get_customized_node_param(0);
    param->epsilon = *(float *)npu_get_customized_node_param(sizeof(long long));
    param->has_scale = *(unsigned int *)npu_get_customized_node_param(sizeof(long long) + sizeof(float));
    param->has_bias = *(unsigned int *)npu_get_customized_node_param(sizeof(long long) + sizeof(float) + sizeof(unsigned int));

    if (param->epsilon <= 0.0f) {
        param->epsilon = 0.00001f;
    }
}

static void custom_layernorm_check_broadcast_shape(unsigned int input_node_idx,
                                                   unsigned int channel,
                                                   unsigned int height,
                                                   unsigned int width,
                                                   const char *name) {
    unsigned int input_channel = npu_get_customized_node_idn_channel(input_node_idx);
    unsigned int input_height = npu_get_customized_node_idn_height(input_node_idx);
    unsigned int input_width = npu_get_customized_node_idn_width(input_node_idx);

    if ((input_channel != 1 && input_channel != channel) ||
        (input_height != 1 && input_height != height) ||
        (input_width != 1 && input_width != width)) {
        sp_log(LOG_FATAL_83Y, "CUSTOM_LAYERNORM %s shape %u,%u,%u cannot broadcast to %u,%u,%u. EXIT!\n",
               name, input_channel, input_height, input_width, channel, height, width);
        exit(0);
    }
}

static float custom_layernorm_get_broadcast_val(unsigned int input_node_idx,
                                                unsigned int c,
                                                unsigned int h,
                                                unsigned int w) {
    unsigned int input_channel = npu_get_customized_node_idn_channel(input_node_idx);
    unsigned int input_height = npu_get_customized_node_idn_height(input_node_idx);
    unsigned int input_width = npu_get_customized_node_idn_width(input_node_idx);

    unsigned int input_c = input_channel == 1 ? 0 : c;
    unsigned int input_h = input_height == 1 ? 0 : h;
    unsigned int input_w = input_width == 1 ? 0 : w;

    return npu_get_customized_node_idn_chw_val_float(input_node_idx, input_c, input_h, input_w);
}

// 10001
// Exchange height with width
void custom_transpose() {
    unsigned int channel = npu_get_customized_node_idn_channel(0);
    unsigned int height = npu_get_customized_node_idn_height(0);
    unsigned int width = npu_get_customized_node_idn_width(0);

    for (unsigned int c = 0; c < channel; c++) {
        for (unsigned int h = 0; h < height; h++) {
            for (unsigned int w = 0; w < width; w++) {
                short val = npu_get_customized_node_idn_chw_val_short(0, c, h, w);
                npu_set_customized_node_odn_chw_val_short(c, w, h, val);
            }
        }
    }
}

// 10002
void custom_div() {
    unsigned int channel = npu_get_customized_node_idn_channel(0);
    unsigned int height = npu_get_customized_node_idn_height(0);
    unsigned int width = npu_get_customized_node_idn_width(0);

    for (unsigned int c = 0; c < channel; c++) {
        short in_val_0_radix = npu_get_customized_node_idn_radix(0, c);
        short in_val_1_radix = npu_get_customized_node_idn_radix(1, c);
        if (in_val_0_radix == in_val_1_radix) {
            for (unsigned int h = 0; h < height; h++) {
                for (unsigned int w = 0; w < width; w++) {
                    short in_val_0_s = npu_get_customized_node_idn_chw_val_short(0, c, h, w);
                    short in_val_1_s = npu_get_customized_node_idn_chw_val_short(1, c, h, w);
                    float out_val_f = (float)in_val_0_s / (float)in_val_1_s;
                    npu_set_customized_node_odn_chw_val_float(c, h, w, out_val_f);
                }
            }
        } else {
            for (unsigned int h = 0; h < height; h++) {
                for (unsigned int w = 0; w < width; w++) {
                    float in_val_0_f = npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                    float in_val_1_f = npu_get_customized_node_idn_chw_val_float(1, c, h, w);
                    float out_val_f = in_val_0_f / in_val_1_f;
                    npu_set_customized_node_odn_chw_val_float(c, h, w, out_val_f);
                }
            }
        }
    }
}

// 10003
void custom_cumsum() {
    unsigned int channel = npu_get_customized_node_idn_channel(0);
    unsigned int height = npu_get_customized_node_idn_height(0);
    unsigned int width = npu_get_customized_node_idn_width(0);

    unsigned int exclusive = (unsigned int)(*(long long *)npu_get_customized_node_param(0));
    unsigned int reverse = (unsigned int)(*(long long *)npu_get_customized_node_param(sizeof(long long)));
    unsigned int axis = (unsigned int)(*(long long *)npu_get_customized_node_param(2 * sizeof(long long)));
    sp_log(LOG_DEBUG_83Y, "exclusive %u, reverse %u, axis %u\n", exclusive, reverse, axis);

    if (axis == 1) {
        float out_val_f = 0;
        for (unsigned int h = 0; h < height; h++) {
            for (unsigned int w = 0; w < width; w++) {
                for (unsigned int c = 0; c < channel; c++) {
                    if (exclusive == 0) {
                        if (reverse == 0) {
                            if (c == 0) {
                                out_val_f = npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                            }
                        } else {
                            if (c == 0) {
                                out_val_f = npu_get_customized_node_idn_chw_val_float(0, (channel - 1 - c), h, w);
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, (channel - 1 - c), h, w);
                            }
                        }
                    } else {
                        if (reverse == 0) {
                            if (c == 0) {
                                out_val_f = 0;
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, (c - 1), h, w);
                            }
                        } else {
                            if (c == 0) {
                                out_val_f = 0;
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, (channel - 1 - (c - 1)), h, w);
                            }
                        }
                    }
                    npu_set_customized_node_odn_chw_val_float(c, h, w, out_val_f);
                }
            }
        }
    } else if (axis == 2) {
        float out_val_f = 0;
        for (unsigned int c = 0; c < channel; c++) {
            for (unsigned int w = 0; w < width; w++) {
                for (unsigned int h = 0; h < height; h++) {
                    if (exclusive == 0) {
                        if (reverse == 0) {
                            if (h == 0) {
                                out_val_f = npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                            }
                        } else {
                            if (h == 0) {
                                out_val_f = npu_get_customized_node_idn_chw_val_float(0, c, (height - 1 - h), w);
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, (height - 1 - h), w);
                            }
                        }
                    } else {
                        if (reverse == 0) {
                            if (h == 0) {
                                out_val_f = 0;
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, (h - 1), w);
                            }
                        } else {
                            if (h == 0) {
                                out_val_f = 0;
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, (height - 1 - (h - 1)), w);
                            }
                        }
                    }
                    npu_set_customized_node_odn_chw_val_float(c, h, w, out_val_f);
                }
            }
        }
    } else if (axis == 3) {
        float out_val_f = 0;
        for (unsigned int c = 0; c < channel; c++) {
            for (unsigned int h = 0; h < height; h++) {
                for (unsigned int w = 0; w < width; w++) {
                    if (exclusive == 0) {
                        if (reverse == 0) {
                            if (w == 0) {
                                out_val_f = npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                            }
                        } else {
                            if (w == 0) {
                                out_val_f = npu_get_customized_node_idn_chw_val_float(0, c, h, (width - 1 - w));
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, h, (width - 1 - w));
                            }
                        }
                    } else {
                        if (reverse == 0) {
                            if (w == 0) {
                                out_val_f = 0;
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, h, (w - 1));
                            }
                        } else {
                            if (w == 0) {
                                out_val_f = 0;
                            } else {
                                out_val_f += npu_get_customized_node_idn_chw_val_float(0, c, h, (width - 1 - (w - 1)));
                            }
                        }
                    }
                    npu_set_customized_node_odn_chw_val_float(c, h, w, out_val_f);
                }
            }
        }
    } else {
        sp_log(LOG_FATAL_83Y, "axis should be 1 or 2 or 3. EXIT!\n");
        exit(0);
    }
}

// 10004
// LayerNorm over the last logical dimension. Parameters:
//   int64 axis, float epsilon, uint32 has_scale, uint32 has_bias.
// If present, scale and bias are input node 1 and input node 2.
void custom_layernorm() {
    CUSTOM_LAYERNORM_PARAM param;
    custom_layernorm_get_param(&param);

    unsigned int channel = npu_get_customized_node_idn_channel(0);
    unsigned int height = npu_get_customized_node_idn_height(0);
    unsigned int width = npu_get_customized_node_idn_width(0);
    unsigned int output_channel = npu_get_customized_node_odn_channel();
    unsigned int output_height = npu_get_customized_node_odn_height();
    unsigned int output_width = npu_get_customized_node_odn_width();

    if (channel != output_channel || height != output_height || width != output_width) {
        sp_log(LOG_FATAL_83Y, "CUSTOM_LAYERNORM input/output shape mismatch. EXIT!\n");
        exit(0);
    }

    if (param.has_scale) {
        custom_layernorm_check_broadcast_shape(1, channel, height, width, "scale");
    }
    if (param.has_bias) {
        custom_layernorm_check_broadcast_shape(param.has_scale ? 2 : 1, channel, height, width, "bias");
    }

    if (param.axis != -1 && param.axis != 1 && param.axis != 2 && param.axis != 3) {
        sp_log(LOG_FATAL_83Y, "CUSTOM_LAYERNORM unsupported axis %lld. Only last-dim LN is supported. EXIT!\n", param.axis);
        exit(0);
    }

    unsigned int scale_node_idx = 1;
    unsigned int bias_node_idx = param.has_scale ? 2 : 1;

    for (unsigned int c = 0; c < channel; c++) {
        for (unsigned int h = 0; h < height; h++) {
            float mean = 0.0f;
            for (unsigned int w = 0; w < width; w++) {
                mean += npu_get_customized_node_idn_chw_val_float(0, c, h, w);
            }
            mean /= (float)width;

            float variance = 0.0f;
            for (unsigned int w = 0; w < width; w++) {
                float val = npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                float diff = val - mean;
                variance += diff * diff;
            }
            variance /= (float)width;

            float inv_std = 1.0f / sqrtf(variance + param.epsilon);
            for (unsigned int w = 0; w < width; w++) {
                float val = npu_get_customized_node_idn_chw_val_float(0, c, h, w);
                float out_val_f = (val - mean) * inv_std;
                if (param.has_scale) {
                    out_val_f *= custom_layernorm_get_broadcast_val(scale_node_idx, c, h, w);
                }
                if (param.has_bias) {
                    out_val_f += custom_layernorm_get_broadcast_val(bias_node_idx, c, h, w);
                }
                npu_set_customized_node_odn_chw_val_float(c, h, w, out_val_f);
            }
        }
    }
}

void regist_custom_func() {
    npu_customized_node_process_register(10001, custom_transpose);
    npu_customized_node_process_register(10002, custom_div);
    npu_customized_node_process_register(10003, custom_cumsum);
    npu_customized_node_process_register(CUSTOM_LAYERNORM_OPCODE, custom_layernorm);
}

void unregist_custom_func() {
    npu_customized_node_proc_func_unregister(10001);
    npu_customized_node_proc_func_unregister(10002);
    npu_customized_node_proc_func_unregister(10003);
    npu_customized_node_proc_func_unregister(CUSTOM_LAYERNORM_OPCODE);
}
