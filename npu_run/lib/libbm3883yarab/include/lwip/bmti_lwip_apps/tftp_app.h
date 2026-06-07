/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/*
 * File:   tftp_example.h
 * Author: dziegel
 *
 * Created on February 17, 2018, 3:43 PM
 */

#ifndef TFTP_EXAMPLE_H
#define TFTP_EXAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Bare board TFTP.
 *
 * As a server
 *  `PUT` from a client: Y
 *  `GET` from a client: X
 * As a client
 *  `PUT` to a server: Y
 *  `GET` from a server: Y
 */

/**
 * @brief Start a TFTP server.
 *
 * @param None
 *
 * @return None
 */
void tftp_server_start();

/**
 * @brief Start a TFTP client.
 *
 * @param None
 *
 * @return None
 */
void tftp_client_start();

/**
 * @brief End the TFTP server/client.
 *
 * @param None
 *
 * @return None
 */
void tftp_session_end();

/**
 * @brief Start a TFTP client get operation.
 *
 * @param host_ip_addr (const char*)
 *  IPv4 address like `192.168.1.10`.
 *
 * @param remote_file_name (const char*)
 *  The file name will be got from the remote server.
 *
 * @param data_save_addr (unsigned int)
 *  The address on RAM that the file data will be saved.
 *
 * @return None
 */
void tftp_client_get(const char* host_ip_addr, const char* remote_file_name, unsigned int data_save_addr);

/**
 * @brief Start a TFTP client put operation.
 *
 * @param host_ip_addr (const char*)
 *  IPv4 address like `192.168.1.10`.
 *
 * @param remote_file_name (const char*)
 *  The file name will be put to the remote server.
 *
 * @param data_start_addr (unsigned int)
 *  The address on RAM that the file data start.
 *
 * @param data_size (unsigned int)
 *  The file data size.
 *
 * @return None
 */
void tftp_client_put(const char* host_ip_addr, const char* remote_file_name, unsigned int data_start_addr, unsigned int data_size);

/**
 * @brief Wait for the last TFTP transfer is done or not.
 *  This is a `while` looping function. If a transfer is done, break the loop and return.
 *  e.g.
 *      As a server
 *          If you want to receive 3 files, you should call this function 3 times.
 *      As a client
 *          If you want to PUT or GET 3 files, you should call this function every time after `tftp_client_put/get()`.
 *
 * @param None
 *
 * @return (unsigned int)
 *  The file size that transfered or received.
 */
unsigned int wait_tftp_tsfr_done();

#ifdef __cplusplus
}
#endif

#endif /* TFTP_EXAMPLE_H */
