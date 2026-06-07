#include <math.h>

#include "bm3883yarab.h"
#include "npu.h"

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

void regist_custom_func() {
    npu_customized_node_process_register(10001, custom_transpose);
    npu_customized_node_process_register(10002, custom_div);
    npu_customized_node_process_register(10003, custom_cumsum);
}

void unregist_custom_func() {
    npu_customized_node_proc_func_unregister(10001);
    npu_customized_node_proc_func_unregister(10002);
    npu_customized_node_proc_func_unregister(10003);
}
