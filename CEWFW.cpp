/**
 * @file CEWFW.cpp
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-08-15
 * 
 * @copyright Copyright (c) 2025
 * 
 */


#include "EWFW/CEWFW.h"

namespace EWFW
{
    CEWFW::CEWFW()
    {

    }

    CEWFW::~CEWFW()
    {

    }

    void CEWFW::EW_Initiate()
    {
        for(auto e : m_ThreadMngr)
        {
            e.second->AppSubcribe(this);
        }

        for(auto e : m_TCPServerMngr)
        {
            e.second->AppSubcribe(this);
        }

        for(auto e : m_TCPClientMngr)
        {
            e.second->AppSubcribe(this);
        }
    }


    EWLIB::STATUS CEWFW::EW_InsertThread(EWLIB::EW_THREAD_ID_T _uiThreadID, CThreadBase* _pThread)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4ThreadMngr);

        bool ret = true;
        auto item = m_ThreadMngr.find(_uiThreadID);
    
        if(item != m_ThreadMngr.end()) {

            ret = false;

        } else {

            m_ThreadMngr[_uiThreadID] = _pThread;
            
        }

        return ret;
    }

    EWLIB::STATUS CEWFW::EW_InsertTCPServer(EWLIB::EW_THREAD_ID_T _uiThreadID, CThreadBase* _pThread)
    {
        return true;
    }

    EWLIB::STATUS CEWFW::EW_InsertTCPClient(EWLIB::EW_THREAD_ID_T _uiThreadID, CThreadBase * _pThread)
    {
        return true;
    }


    EWLIB::STATUS CEWFW::EW_RunThread(EWLIB::EW_THREAD_ID_T _uiThreadID)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4ThreadMngr);

        bool ret = true;
        auto item = m_ThreadMngr.find(_uiThreadID);

        if(item != m_ThreadMngr.end()) {
            item->second->Run();
        } else {
            ret = false;
        }

        return ret;
    }

    EWLIB::STATUS CEWFW::EW_WaitThread(EWLIB::EW_THREAD_ID_T _uiThreadID)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4ThreadMngr);

        bool ret = true;
        auto item = m_ThreadMngr.find(_uiThreadID);

        if(item != m_ThreadMngr.end()) {
            item->second->Wait();
        } else {
            ret = false;
        }

        return ret;
    }

    EWLIB::STATUS CEWFW::EW_StopThread(EWLIB::EW_THREAD_ID_T _uiThreadID)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4ThreadMngr);

        bool ret = true;
        auto item = m_ThreadMngr.find(_uiThreadID);

        if(item != m_ThreadMngr.end()) {
            item->second->Terminate();
            item->second->Join();
        } else {
            ret = false;
        }

        return ret;
    }

    EWLIB::STATUS CEWFW::EW_JoinThread(EWLIB::EW_THREAD_ID_T _uiThreadID)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4ThreadMngr);
        
        bool ret = true;
        auto item = m_ThreadMngr.find(_uiThreadID);

        if(item != m_ThreadMngr.end()) { 
            item->second->Join();
        } else {
            ret = false;
        }

        return ret;
    }

    EWLIB::STATUS CEWFW::EW_DetachThread(EWLIB::EW_THREAD_ID_T _uiThreadID)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4ThreadMngr);
        
        bool ret = true;
        auto item = m_ThreadMngr.find(_uiThreadID);

        if(item != m_ThreadMngr.end()) {
            item->second->Detach();
        } else {
            ret = false;
        }

        return ret;
    }
    
    EWLIB::ST_THREAD_CONTROL_BLOCK_T CEWFW::EWFW_ThreadInfo(EWLIB::EW_THREAD_ID_T _uiThreadID)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4ThreadMngr);

        EWLIB::ST_THREAD_CONTROL_BLOCK_T ret;
        auto item = m_ThreadMngr.find(_uiThreadID);

        if(item != m_ThreadMngr.end()) {
            ret = item->second->getTCBInfo();
        } else {
            ret = {0, };
        }

        return ret;
    }

    EWLIB::STATUS CEWFW::EW_MsgSend(EWLIB::EW_THREAD_ID_T _uiTo, ST_MSG_Q_T * _pMsg)
    {
        EWLIB::EW_LOCK_GUARD_MUTEX_T lg(m_mtx4MsgMngr);

        bool ret = true;
        auto item = m_ThreadMngr.find(_uiTo);

        if(item != m_ThreadMngr.end()) {

            EWLIB::EW_MSGQ_ID_T tID = item->second->getMsgID();

            int send = item->second->SendMsg(tID, reinterpret_cast<EWLIB::BYTE*>(_pMsg));
            if(send < 0)
            {
                ret = false;
            }

        } else {
            
            ret = false;
        }

        return ret;
    }



} /* namespace EWAPP */