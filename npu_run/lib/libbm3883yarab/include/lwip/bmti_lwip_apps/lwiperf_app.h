/*
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
 * SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT
 * OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
 * OF SUCH DAMAGE.
 *
 * This file is part of the lwIP TCP/IP stack.
 *
 * Author: Dirk Ziegelmeier <dziegel@gmx.de>
 *
 */

#ifndef LWIPERF_EXAMPLE_H
#define LWIPERF_EXAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Start a lwiperf TCP server.
 *
 * @param None
 *
 * @return handle (void*)
 *  A handle of lwiperf server.
 */
void* lwiperf_tcp_server_start();

/**
 * @brief Start a lwiperf TCP client.
 *  The client will end when the test completed.
 *
 * @param host_ip_addr (const char*)
 *  IPv4 address like `192.168.1.10`.
 *
 * @param test_seconds (unsigned int)
 *  Test seconds.
 *
 * @return lwiperf_client_handle (void*)
 *  A handle of lwiperf client.
 */
void* lwiperf_tcp_client_start(const char* host_ip_addr, unsigned int test_seconds);

/**
 * @brief End a lwiperf session by given handle.
 *
 * @param lwiperf_handle (void*)
 *
 * @return None
 */
void lwiperf_session_end(void* lwiperf_handle);

#ifdef __cplusplus
}
#endif

#endif /* LWIPERF_EXAMPLE_H */
