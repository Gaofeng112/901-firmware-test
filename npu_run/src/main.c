#define NPU_FERQ 600

// #define NPU_CASE_TEST
// #define PC_NPU_DEMO
#define CPU_ONE_CASE_TEST

#ifdef NPU_CASE_TEST

#define USE_NET_TRANSFER 1

#include "bm3883yarab.h"
#include "customized_node_test.h"
#include "npu.h"
#include "npu_compile_flag.h"

#define NET_BIN_DL_ADDR (0x10000000)
#define INPUT_BIN_DL_ADDR (0x20000000)
#define GOLDEN_BIN_DL_ADDR (0x30000000)

#define FPS_TEST_SECONDS 10
#define AUTO_TEST_SECONDS 60

void npu_case_test() {
    npu_power_on(NPU_FERQ);
    npu_init();

#if USE_NET_TRANSFER == 1
    netif_wait_is_up();
    tftp_client_start();
#endif

    regist_custom_func();

    // sp_set_log_level(LOG_TRACE_83Y);

    sp_log(LOG_PRINT_83Y, "NET_BIN_DL_ADDR 0x%x\n", NET_BIN_DL_ADDR);
    sp_log(LOG_PRINT_83Y, "INPUT_BIN_DL_ADDR 0x%x\n", INPUT_BIN_DL_ADDR);
    sp_log(LOG_PRINT_83Y, "GOLDEN_BIN_DL_ADDR 0x%x\n", GOLDEN_BIN_DL_ADDR);
    while (1) {
        sp_log(LOG_PRINT_83Y, "Please set case directory in 'Current Directory' in TFTP32, then input command below.\n");
        sp_log(LOG_PRINT_83Y, "  '0': Quit.\n");
        sp_log(LOG_PRINT_83Y, "  '1': Download case and start test.\n");
        sp_log(LOG_PRINT_83Y, "  '2': Retest the last case.\n");
        sp_log(LOG_PRINT_83Y, "  '3': Set new NPU frequency and soft reset.\n");
        sp_log(LOG_PRINT_83Y, "  '4': Download case and start compare golden for %u test seconds.\n", AUTO_TEST_SECONDS);
        sp_log(LOG_PRINT_83Y, "  '5': Redo the '4' test. MUST do '4' or '1' before running this option.\n");

        char input = serial_getc();
        sp_log(LOG_PRINT_83Y, "%c\n", input);
        if (input == '0') {
            sp_log(LOG_PRINT_83Y, "Quit.\n");
            break;
        } else if (input == '1') {
#if USE_NET_TRANSFER == 1
#if AXI_DMAC_TO_IMPL_WDMA == 0
            tftp_client_get("192.168.1.10", "net.bin", NET_BIN_DL_ADDR);
#elif AXI_DMAC_TO_IMPL_WDMA == 1
            tftp_client_get("192.168.1.10", "net_nbowt.bin", NET_BIN_DL_ADDR);
#endif
            unsigned int bytes_recved = wait_tftp_tsfr_done();
            if (NET_BIN_DL_ADDR + bytes_recved > INPUT_BIN_DL_ADDR) {
                sp_log(LOG_ERROR_83Y, "net.bin size 0x%x, will cover 0x%x ~ 0x%x, conflict with INPUT_BIN_DL_ADDR 0x%x. Restart.\n", bytes_recved, NET_BIN_DL_ADDR, (NET_BIN_DL_ADDR + bytes_recved), INPUT_BIN_DL_ADDR);
                continue;
            }
#endif

            NPU_CASE_DEF *model = npu_load_case(NET_BIN_DL_ADDR, INPUT_BIN_DL_ADDR, GOLDEN_BIN_DL_ADDR);
            if (model == NULL) {
                continue;
            } else {
                npu_set_curr_case(model);
            }

#if NPU_COMPARE_GOLDEN_MODE == 1 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
#if USE_NET_TRANSFER == 1
            tftp_client_get("192.168.1.10", "input.bin", INPUT_BIN_DL_ADDR);
            wait_tftp_tsfr_done();
            tftp_client_get("192.168.1.10", "golden_all.bin", GOLDEN_BIN_DL_ADDR);
            wait_tftp_tsfr_done();
#endif

            npu_execute_case_compare_golden();
            // unsigned int i = 0;
            // while (1) {
            //     sp_log(LOG_PRINT_83Y, "********** %u **********\n", i++);
            //     npu_execute_case_compare_golden();
            // }
#endif
#if NPU_PRINT_VERBOSE == 0 && NPU_COMPARE_GOLDEN_MODE == 0 && NPU_FPS_TEST_MODE == 1 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
            // npu_print_npu_hardware_properties();
            npu_execute_case_fps_test(FPS_TEST_SECONDS);

//             double fps_avg = npu_execute_case_fps_test(10);
// #define NET_OPS 65864896000
//             double net_tops = (unsigned long long)NET_OPS / 1000000000000.0;
//             sp_log(LOG_PRINT_83Y, "NPU TOPS = NET_TOPS * FPS_AVG\n");
//             sp_log(LOG_PRINT_83Y, "                = %.4lf * %.4lf\n", net_tops, fps_avg);
//             sp_log(LOG_PRINT_83Y, "                = %.4lf\n", (net_tops * fps_avg));
#endif
#if NPU_COMPARE_GOLDEN_MODE == 0 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 1
            npu_execute_case_node_exec_time_analyze();
#endif

            npu_free_case(model);
            sp_log(LOG_PRINT_83Y, "\n");
        } else if (input == '2') {
            NPU_CASE_DEF *model = npu_load_case(NET_BIN_DL_ADDR, INPUT_BIN_DL_ADDR, GOLDEN_BIN_DL_ADDR);
            if (model == NULL) {
                continue;
            } else {
                npu_set_curr_case(model);
            }
#if NPU_COMPARE_GOLDEN_MODE == 1 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
            npu_execute_case_compare_golden();
#endif
#if NPU_PRINT_VERBOSE == 0 && NPU_COMPARE_GOLDEN_MODE == 0 && NPU_FPS_TEST_MODE == 1 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
            npu_execute_case_fps_test(FPS_TEST_SECONDS);
#endif
#if NPU_COMPARE_GOLDEN_MODE == 0 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 1
            npu_execute_case_node_exec_time_analyze();
#endif

            npu_free_case(model);
            sp_log(LOG_PRINT_83Y, "\n");
        } else if (input == '3') {
            sp_log(LOG_PRINT_83Y, "Please input new frequency and soft reset NPU (10 ~ 700): ");
            char new_freq_str[4];
            serial_gets(new_freq_str, 4);
            unsigned int new_freq = (unsigned int)atoi(new_freq_str);
            if (new_freq > 700) {
                sp_log(LOG_PRINT_83Y, "Invalid input of new frequency. Please retry.\n");
                continue;
            } else {
                npu_hardreset_all(new_freq);
            }
        } else if (input == '4') {
#if USE_NET_TRANSFER == 1
#if AXI_DMAC_TO_IMPL_WDMA == 0
            tftp_client_get("192.168.1.10", "net.bin", NET_BIN_DL_ADDR);
#elif AXI_DMAC_TO_IMPL_WDMA == 1
            tftp_client_get("192.168.1.10", "net_nbowt.bin", NET_BIN_DL_ADDR);
#endif
            unsigned int bytes_recved = wait_tftp_tsfr_done();
            if (NET_BIN_DL_ADDR + bytes_recved > INPUT_BIN_DL_ADDR) {
                sp_log(LOG_ERROR_83Y, "net.bin size 0x%x, will cover 0x%x ~ 0x%x, conflict with INPUT_BIN_DL_ADDR 0x%x. Restart.\n", bytes_recved, NET_BIN_DL_ADDR, (NET_BIN_DL_ADDR + bytes_recved), INPUT_BIN_DL_ADDR);
                continue;
            }
#endif

            NPU_CASE_DEF *model = npu_load_case(NET_BIN_DL_ADDR, INPUT_BIN_DL_ADDR, GOLDEN_BIN_DL_ADDR);
            if (model == NULL) {
                continue;
            } else {
                npu_set_curr_case(model);
            }

#if NPU_COMPARE_GOLDEN_MODE == 1 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
#if USE_NET_TRANSFER == 1
            tftp_client_get("192.168.1.10", "input.bin", INPUT_BIN_DL_ADDR);
            wait_tftp_tsfr_done();
            tftp_client_get("192.168.1.10", "golden_all.bin", GOLDEN_BIN_DL_ADDR);
            wait_tftp_tsfr_done();
#endif
            int ret = 0;
            unsigned int execute_times = 1;
            unsigned int st = get_system_ms();
            while (1) {
                unsigned int et = get_system_ms();
                if (et - st >= AUTO_TEST_SECONDS * 1000) {
                    break;
                }
                sp_log(LOG_PRINT_83Y, "%u:\n", execute_times);
                ret = npu_execute_case_compare_golden();
                execute_times++;

                if (ret == 1) {
                    sp_log(LOG_ERROR_83Y, "Test interrupted with errors happened.\n");
                    break;
                }
            }
            if (ret == 0) {
                sp_log(LOG_PRINT_83Y, "Test %u seconds finished.\n", AUTO_TEST_SECONDS);
            } else {
                sp_log(LOG_PRINT_83Y, "Test end with errors. Please check.\n");
            }
#endif
            npu_free_case(model);
            sp_log(LOG_PRINT_83Y, "\n");
        } else if (input == '5') {
            NPU_CASE_DEF *model = npu_load_case(NET_BIN_DL_ADDR, INPUT_BIN_DL_ADDR, GOLDEN_BIN_DL_ADDR);
            if (model == NULL) {
                continue;
            } else {
                npu_set_curr_case(model);
            }

#if NPU_COMPARE_GOLDEN_MODE == 1 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
            int ret = 0;
            unsigned int execute_times = 1;
            unsigned int st = get_system_ms();
            while (1) {
                unsigned int et = get_system_ms();
                if (et - st >= AUTO_TEST_SECONDS * 1000) {
                    break;
                }
                sp_log(LOG_PRINT_83Y, "%u:\n", execute_times);
                ret = npu_execute_case_compare_golden();
                execute_times++;

                if (ret == 1) {
                    sp_log(LOG_ERROR_83Y, "Test interrupted with errors happened.\n");
                    break;
                }
            }
            if (ret == 0) {
                sp_log(LOG_PRINT_83Y, "Test %u seconds finished.\n", AUTO_TEST_SECONDS);
            } else {
                sp_log(LOG_PRINT_83Y, "Test end with errors. Please check.\n");
            }
#endif
            npu_free_case(model);
            sp_log(LOG_PRINT_83Y, "\n");
        } else {
            sp_log(LOG_ERROR_83Y, "Invalid input '%c'. Please enter again.\n", input);
        }
    }
    sp_log(LOG_PRINT_83Y, "\n");

    unregist_custom_func();

#if USE_NET_TRANSFER == 1
    tftp_session_end();
#endif

    npu_free();
    npu_power_off();
}
#endif

#ifdef PC_NPU_DEMO
#include "bm3883yarab.h"
#include "npu.h"
#include "npu_compile_flag.h"
#include "post_proc_list.h"


// #define MOBILENET_V2_PC_NPU_DEMO
// #define RESNET34_PC_NPU_DEMO
// #define RESNET50_PC_NPU_DEMO
// #define VGG16_PC_NPU_DEMO
// #define YOLOV3_DARKNET_PC_NPU_DEMO
// #define YOLOV3_DARKNET_8BIT_PC_NPU_DEMO
// #define YOLOV3_KERAS_PC_NPU_DEMO
// #define YOLOV3_TINY_PC_NPU_DEMO
// #define YOLOV4_PC_NPU_DEMO
// #define YOLOV5S_12BITSILU_PC_NPU_DEMO
// #define YOLOV8S_PC_NPU_DEMO
#define VIT_PC_NPU_DEMO

#ifdef MOBILENET_V2_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef RESNET34_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef RESNET50_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef VIT_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef VGG16_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x30000000
#define POST_RES_OUTPUT_ADDR 0x38000000
#endif
#ifdef YOLOV3_DARKNET_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef YOLOV3_DARKNET_8BIT_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef YOLOV3_KERAS_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef YOLOV3_TINY_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef YOLOV4_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef YOLOV5S_12BITSILU_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif
#ifdef YOLOV8S_PC_NPU_DEMO
#define NET_BIN_ADDR 0x20000000
#define SWAP_SPACE_ADDR 0x28000000
#define POST_RES_OUTPUT_ADDR 0x30000000
#endif

#define PC_IP "192.168.1.10"
#define INPUT_DATA_RECV_COMM_PORT 8888

#include "lwip/udp.h"
static unsigned int recvd_data_length = 0;
static volatile unsigned int INPUT_READY_FLAG = 0;
void input_data_recv_udp_recv_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, const ip_addr_t *addr, u16_t port) {
    LWIP_UNUSED_ARG(arg);
    // LWIP_UNUSED_ARG(upcb);
    // LWIP_UNUSED_ARG(addr);
    LWIP_UNUSED_ARG(port);

    // If last frame is not proceeded, return.
    if (INPUT_READY_FLAG == 1) {
        return;
    }

    // Get packet id
    unsigned int packet_id = 0;
    unsigned int packet_id_addr = (unsigned int)&packet_id;
    unsigned int payload_addr = (unsigned int)p->payload;
    *(unsigned char *)(packet_id_addr + 0x0) = *(unsigned char *)(payload_addr + 0x0);
    *(unsigned char *)(packet_id_addr + 0x1) = *(unsigned char *)(payload_addr + 0x1);
    *(unsigned char *)(packet_id_addr + 0x2) = *(unsigned char *)(payload_addr + 0x2);
    *(unsigned char *)(packet_id_addr + 0x3) = *(unsigned char *)(payload_addr + 0x3);
    // sp_log_force(LOG_PRINT_83Y, "packet_id %u\n", packet_id);

    // Image start
    if (packet_id == 0) {
        recvd_data_length = 0;
    }

    // Copy data to input.bin
    unsigned int data_length = p->len - sizeof(unsigned int);
    MEMCPY(SWAP_SPACE_ADDR + recvd_data_length, payload_addr + sizeof(unsigned int), data_length);
    recvd_data_length += data_length;
    pbuf_free(p);

    // Image end
    if (packet_id == 0xffffffff) {
        if (INPUT_READY_FLAG == 0) {
            INPUT_READY_FLAG = 1;
            // sp_log_force(LOG_PRINT_83Y, "IMG RECV OK.\n");
        } else {
            sp_log_force(LOG_FATAL_83Y, "input_data_recv_udp_recv_callback: packet_id == 0xffffffff, INPUT_READY_FLAG == 1. EXIT!\n");
            exit(0);
        }
    }

    // Response packet_id
    struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, sizeof(unsigned int), PBUF_RAM);
    payload_addr = (unsigned int)send_pbuf->payload;
    *(unsigned char *)(payload_addr + 0x0) = *(unsigned char *)(packet_id_addr + 0x0);
    *(unsigned char *)(payload_addr + 0x1) = *(unsigned char *)(packet_id_addr + 0x1);
    *(unsigned char *)(payload_addr + 0x2) = *(unsigned char *)(packet_id_addr + 0x2);
    *(unsigned char *)(payload_addr + 0x3) = *(unsigned char *)(packet_id_addr + 0x3);
    sync_l1_l2_specified_only_clean(payload_addr, sizeof(unsigned int), IS_DCACHE);
    err_t udp_send_status = udp_sendto(upcb, send_pbuf, addr, INPUT_DATA_RECV_COMM_PORT);
    pbuf_free(send_pbuf);
    if (udp_send_status != ERR_OK) {
        sp_log_force(LOG_ERROR_83Y, "udp_send_status != ERR_OK, %u\n", udp_send_status);
    }
    // sp_log_force(LOG_PRINT_83Y, "packet_id %u send ack\n", packet_id);
}

void pc_npu_demo() {
    npu_power_on(NPU_FERQ);
    npu_init();

    netif_wait_is_up();

    tftp_client_start();
#if AXI_DMAC_TO_IMPL_WDMA == 0
    tftp_client_get("192.168.1.10", "net.bin", NET_BIN_ADDR);
#elif AXI_DMAC_TO_IMPL_WDMA == 1
    tftp_client_get("192.168.1.10", "net_nbowt.bin", NET_BIN_ADDR);
#endif
    wait_tftp_tsfr_done();
    tftp_session_end();

    NPU_CASE_DEF *model = npu_load_case(NET_BIN_ADDR, SWAP_SPACE_ADDR, 0);
    npu_set_curr_case(model);
    // npu_print_case_params(model);

    struct udp_pcb *input_data_recv_udp_pcb = udp_new();
    udp_bind(input_data_recv_udp_pcb, IP_ADDR_ANY, INPUT_DATA_RECV_COMM_PORT);
    udp_recv(input_data_recv_udp_pcb, input_data_recv_udp_recv_callback, NULL);
    sp_log(LOG_PRINT_83Y, "PC_NPU UDP AGENT STARTED.\n");
    ip_addr_t pc_ip;
    ipaddr_aton(PC_IP, &pc_ip);

#ifdef MOBILENET_V2_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Mobilenet_v2 running...\n");
#endif
#ifdef RESNET34_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Resnet34 running...\n");
#endif
#ifdef RESNET50_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Resnet50 running...\n");
#endif
#ifdef VIT_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Vit running...\n");
#endif    
#ifdef VGG16_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Vgg16 running...\n");
#endif
#ifdef YOLOV3_DARKNET_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Yolov3_darknet running...\n");
#endif
#ifdef YOLOV3_DARKNET_8BIT_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Yolov3_darknet_8bit running...\n");
#endif
#ifdef YOLOV3_KERAS_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Yolov3_keras running...\n");
#endif
#ifdef YOLOV3_TINY_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Yolov3_tiny running...\n");
#endif
#ifdef YOLOV4_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Yolov4 running...\n");
#endif
#ifdef YOLOV5S_12BITSILU_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Yolov5s_12bitsilu running...\n");
#endif
#ifdef YOLOV8S_PC_NPU_DEMO
    sp_log(LOG_PRINT_83Y, "Yolov8s running...\n");
#endif

    while (1) {
        if (INPUT_READY_FLAG == 1) {
            npu_execute_case_one_time();
            INPUT_READY_FLAG = 0;

#ifdef MOBILENET_V2_PC_NPU_DEMO
            mobilenet_v2_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int send_size = sizeof(unsigned int);  // sizeof(label_num)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef RESNET34_PC_NPU_DEMO
            resnet34_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int send_size = sizeof(unsigned int);  // sizeof(label_num)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef RESNET50_PC_NPU_DEMO
            resnet50_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int send_size = sizeof(unsigned int);  // sizeof(label_num)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif

#ifdef VIT_PC_NPU_DEMO
            vit_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int send_size = sizeof(unsigned int);  // sizeof(label_num)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef VGG16_PC_NPU_DEMO
            vgg16_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int send_size = sizeof(unsigned int);  // sizeof(label_num)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef YOLOV3_DARKNET_PC_NPU_DEMO
            yolov3_darknet_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int detect_box_num = *(unsigned int *)POST_RES_OUTPUT_ADDR;
            unsigned int send_size = sizeof(unsigned int) + detect_box_num * 6 * 4;  // detect_box_num * sizeof(box)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef YOLOV3_DARKNET_8BIT_PC_NPU_DEMO
            yolov3_darknet_8bit_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int detect_box_num = *(unsigned int *)POST_RES_OUTPUT_ADDR;
            unsigned int send_size = sizeof(unsigned int) + detect_box_num * 6 * 4;  // detect_box_num * sizeof(box)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef YOLOV3_KERAS_PC_NPU_DEMO
            yolov3_keras_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int detect_box_num = *(unsigned int *)POST_RES_OUTPUT_ADDR;
            unsigned int send_size = sizeof(unsigned int) + detect_box_num * 6 * 4;  // detect_box_num * sizeof(box)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef YOLOV3_TINY_PC_NPU_DEMO
            yolov3_tiny_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int detect_box_num = *(unsigned int *)POST_RES_OUTPUT_ADDR;
            unsigned int send_size = sizeof(unsigned int) + detect_box_num * 6 * 4;  // detect_box_num * sizeof(box)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef YOLOV4_PC_NPU_DEMO
            yolov4_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int detect_box_num = *(unsigned int *)POST_RES_OUTPUT_ADDR;
            unsigned int send_size = sizeof(unsigned int) + detect_box_num * 6 * 4;  // detect_box_num * sizeof(box)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef YOLOV5S_12BITSILU_PC_NPU_DEMO
            yolov5s_12bitsilu_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int detect_box_num = *(unsigned int *)POST_RES_OUTPUT_ADDR;
            unsigned int send_size = sizeof(unsigned int) + detect_box_num * 6 * 4;  // detect_box_num * sizeof(box)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
#ifdef YOLOV8S_PC_NPU_DEMO
            yolov8s_post_proc(POST_RES_OUTPUT_ADDR);
            unsigned int detect_box_num = *(unsigned int *)POST_RES_OUTPUT_ADDR;
            unsigned int send_size = sizeof(unsigned int) + detect_box_num * 6 * 4;  // detect_box_num * sizeof(box)
            struct pbuf *send_pbuf = pbuf_alloc(PBUF_TRANSPORT, send_size, PBUF_RAM);
            MEMCPY(send_pbuf->payload, (void *)POST_RES_OUTPUT_ADDR, send_size);
            udp_sendto(input_data_recv_udp_pcb, send_pbuf, &pc_ip, PC_NPU_COMM_PORT);
            pbuf_free(send_pbuf);
#endif
        }
    }

    udp_remove(input_data_recv_udp_pcb);

    npu_free();
    npu_power_off();
}
#endif

#ifdef CPU_ONE_CASE_TEST
#define NET_BIN_DL_ADDR (0x20000000)
#define INPUT_BIN_DL_ADDR (0x40000000)
#define POST_RES_OUTPUT_ADDR (0x50000000)
#include "bm3883yarab.h"
#include "customized_node_test.h"
#include "npu.h"
#include "post_proc_list.h"

/*
void cpu_one_case_test() {
    sp_set_log_level(LOG_TRACE_83Y);
    npu_power_on(NPU_FERQ);
    npu_init();

    netif_wait_is_up();

    tftp_client_start();
#if AXI_DMAC_TO_IMPL_WDMA == 0
    tftp_client_get("192.168.1.10", "net.bin", NET_BIN_DL_ADDR);
#endif
    uint32_t temp = wait_tftp_tsfr_done();
    tftp_session_end();
    if (NET_BIN_DL_ADDR + temp > INPUT_BIN_DL_ADDR) {
        exit(0);
    }

    NPU_CASE_DEF *model = npu_load_case(NET_BIN_DL_ADDR, INPUT_BIN_DL_ADDR, 0);

    npu_set_curr_case(model);

    npu_execute_case_one_time();

    npu_free_case(model);
    npu_free();
    npu_power_off();
}
*/

void cpu_one_case_test() {
    sp_set_log_level(LOG_TRACE_83Y);
    npu_power_on(NPU_FERQ);
    npu_init();

    netif_wait_is_up();

    tftp_client_start();
#if AXI_DMAC_TO_IMPL_WDMA == 0
    tftp_client_get("192.168.1.10", "net.bin", NET_BIN_DL_ADDR);
#endif
    uint32_t temp = wait_tftp_tsfr_done();
    // tftp_session_end(); // <-- 从这里移除！

    if (NET_BIN_DL_ADDR + temp > INPUT_BIN_DL_ADDR) {
        // 如果内存冲突，可以先结束TFTP再退出
        tftp_session_end();
        exit(0);
    }
    tftp_client_get("192.168.1.10", "input.bin", INPUT_BIN_DL_ADDR);
    temp = wait_tftp_tsfr_done();

    regist_custom_func();

    NPU_CASE_DEF *model = npu_load_case(NET_BIN_DL_ADDR, INPUT_BIN_DL_ADDR , 0);
    if (model == NULL) {
        sp_log(LOG_ERROR_83Y, "npu_load_case failed. EXIT!\n");
        tftp_session_end();
        unregist_custom_func();
        npu_free();
        npu_power_off();
        return;
    }

    npu_set_curr_case(model);

    npu_execute_case_one_time(); // 模型推理在此完成

    // ======================= 新增代码开始 =======================
    
    sp_log(LOG_PRINT_83Y, "Model execution finished. Starting post-processing and upload...\n");

    // 1. 调用后处理函数，将NPU输出结果拷贝到指定内存地址
    //    POST_RES_OUTPUT_ADDR 在这个宏下被定义为 0x50000000
    //vit
    // int output_c = 1; 
    // int output_h = 1; 
    // int output_w = 1000;
    //mobilenet
    int output_c = 1; 
    int output_h = 1; 
    int output_w = 1000;

    vit_post_proc(POST_RES_OUTPUT_ADDR, output_c , output_h , output_w);
    
    // 2. 定义要发送数据的大小。
    unsigned int send_size = sizeof(float) * output_c * output_h * output_w; 

    sp_log(LOG_PRINT_83Y, "Uploading output.bin (size: %u bytes) to 192.168.1.10...\n", send_size);
    
    // 3. 使用 tftp_client_put 将结果上传到上位机
    tftp_client_put("192.168.1.10", "output.bin", POST_RES_OUTPUT_ADDR, send_size);
    
    temp=wait_tftp_tsfr_done(); // 等待上传完成
    if(temp == send_size)
    {
        sp_log(LOG_PRINT_83Y, "Upload finished successfully!\n");
    }else{
        sp_log(LOG_PRINT_83Y, "Failed!!!\n");
    }
    
    
    // ======================= 新增代码结束 =======================

    // 在所有操作完成后再结束 TFTP 会话
    tftp_session_end(); // <-- 移动到这里！

    npu_free_case(model);
    unregist_custom_func();
    npu_free();
    npu_power_off();
}

#endif

int main() {
#ifdef NPU_CASE_TEST
    npu_case_test();
#endif

#ifdef PC_NPU_DEMO
    pc_npu_demo();
#endif
#ifdef CPU_ONE_CASE_TEST
    cpu_one_case_test();
#endif
}
