/**
 * @file EW_TCPServerBase.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-09-11
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef __EWFW_TASK_THREAD_EW_TCPSERVERBASE_H_
#define __EWFW_TASK_THREAD_EW_TCPSERVERBASE_H_

#include "EWFW/stdEWFW.h"
#include "EWLIB/stdEWLIB.h"
#include "EWLIB/stdLinux.h"

#include "EWLIB/Task/Thread/CThread.h"
#include "EWLIB/Communication/Ethernet/TCP/CTCPServer.h"

namespace EWFW
{
    class CTCPServerBase : public EWLIB::CThread, public EWLIB::CTCPServer
    {    
    public:
        CTCPServerBase(EWLIB::EW_THREAD_NAME_T      _strThreadName
                     , EWLIB::EW_THREAD_ID_T        _uiThreadID
                     , EWLIB::EW_PORT_T             _usLocalPort);
        virtual ~CTCPServerBase();

    public:
        void OnSend(std::string _strWhere, const char* _strBuffer, const size_t _iBufferSize);

    private:
        virtual void PreOperate()   final;
        virtual void Operate()      final;
        virtual void PostOperate()  final;

    protected:
        virtual int OnReceive(char * Buffer, const size_t BufferSize)    override;
        virtual void OnSend(char * Buffer, const size_t BufferSize)       override;

    private:
        // For Epoll
        EWLIB::EW_EPOLL_T                  m_iEpoll;
        
        EWLIB::EW_EPOLL_EVENT_T            m_stEpollEvent;

        EWLIB::EW_EPOLL_EVENT_BUFFER_T     m_arrEpollEvent;

        EWFW_TCP_CLIENT_RECVBUFFER_UMAP_T   m_umRecvBuffer;

    }; /* class CTCPServer */

} /* namespace EWFW */
#endif /* __EWFW_TASK_THREAD_EW_TCPSERVERBASE_H_ */