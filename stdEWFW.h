/**
 * @file stdEWFW.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-08-15
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef __EWFW_STD_EWFW_H__
#define __EWFW_STD_EWFW_H__

#include "EWLIB/stdC++17.h"
#include "EWLIB/stdEWLIB.h"
#include "EWFW/Task/Thread/EW_ThreadBase.h"

namespace EWFW
{

    using MAGIC         = uint8_t;      // 1byte * 4
    using SOURCE_T      = uint16_t;     // 2byte
    using DEST_T        = uint16_t;     // 2byte
    using CMD_T         = uint16_t;     // 2byte
    using CLASS_T       = uint16_t;     // 2byte
    using PACKET_SIZE_T = uint64_t;     // 8byte

    // TCP
    struct ST_PACKET_HEADER_T {
        MAGIC           magic[4]    ;
        SOURCE_T        usSource    ;
        DEST_T          usDest      ;
        CMD_T           usCmd       ;
        CLASS_T         usClass     ;
        PACKET_SIZE_T   ulSize      ;
    } __attribute__((packed));

    using EWFW_TCP_SERVER_ID_T = uint32_t;

    // IPC(MsgQ)

    struct ST_MSG_Q_T 
    {
        MAGIC           magic[2]    ;
        SOURCE_T        usSource    ;
        DEST_T          usDest      ;
        CMD_T           usCmd       ;
    } __attribute__((packed));

    // Manager
    using EWFW_TASK_MNGR_UMAP_T         = std::unordered_map<EWLIB::EW_THREAD_ID_T, CThreadBase*>;
    using EWFW_TCP_SERVER_MNGR_UMAP_T   = std::unordered_map<EWLIB::EW_THREAD_ID_T, CThreadBase*>;
    using EWFW_TCP_CLIENT_MNGR_UMAP_T   = std::unordered_map<EWLIB::EW_THREAD_ID_T, CThreadBase*>;

    // TCP
    using EWFW_TCP_CLIENT_RECVBUFFER_UMAP_T = std::unordered_map<EWLIB::EW_SOCKET_T, EWLIB::EW_RECV_DATA_BUFFER_T>;
}

#endif /* __EWFW_STD_EWFW_H__ */