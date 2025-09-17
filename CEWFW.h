/**
 * @file CEWFW.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-08-15
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef __EWFW_CEWFW_H__
#define __EWFW_CEWFW_H__

#include "EWFW/stdEWFW.h"
#include "EWFW/Task/Thread/EW_ThreadBase.h"

namespace EWFW
{
    class CEWFW
    {
    public:
        CEWFW();
        virtual ~CEWFW();

    public:
        void EW_Initiate();

        EWLIB::STATUS EW_InsertThread(EWLIB::EW_THREAD_ID_T _uiThreadID, CThreadBase* _pThread);
        EWLIB::STATUS EW_InsertTCPServer(EWLIB::EW_THREAD_ID_T _uiThreadID, CThreadBase * _pThread);
        EWLIB::STATUS EW_InsertTCPClient(EWLIB::EW_THREAD_ID_T _uiThreadID, CThreadBase* _pThread);

        EWLIB::STATUS EW_RunThread(EWLIB::EW_THREAD_ID_T _uiThreadID);
        EWLIB::STATUS EW_WaitThread(EWLIB::EW_THREAD_ID_T _uiThreadID);
        EWLIB::STATUS EW_StopThread(EWLIB::EW_THREAD_ID_T _uiThreadID);

        EWLIB::STATUS EW_JoinThread(EWLIB::EW_THREAD_ID_T _uiThreadID);
        EWLIB::STATUS EW_DetachThread(EWLIB::EW_THREAD_ID_T _uiThreadID);
        EWLIB::ST_THREAD_CONTROL_BLOCK_T EWFW_ThreadInfo(EWLIB::EW_THREAD_ID_T _uiThreadID);

        EWLIB::STATUS EW_MsgSend(EWLIB::EW_THREAD_ID_T _uiTo, ST_MSG_Q_T * _pMsg);

    private:
        EWFW_TASK_MNGR_UMAP_T               m_ThreadMngr;
        EWFW_TCP_SERVER_MNGR_UMAP_T         m_TCPServerMngr;
        EWFW_TCP_CLIENT_MNGR_UMAP_T         m_TCPClientMngr;

    private:
        EWLIB::EW_MUTEX_T                   m_mtx4MsgMngr;
        EWLIB::EW_MUTEX_T                   m_mtx4ThreadMngr;


    }; /* class CApp */

} /* namespace EWFW*/
#endif /* __EWFW_CEWFW_H__ */