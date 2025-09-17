/**
 * @file EW_ThreadBase.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-08-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef __EWFW_TASK_EW_THREAD_THREADBASE_H__
#define __EWFW_TASK_EW_THREAD_THREADBASE_H__

#include "EWLIB/Task/Thread/CThread.h"
#include "EWLIB/Communication/IPC/CMsgQ.h"

namespace EWFW
{

    class CEWFW;

    class CThreadBase : public EWLIB::CThread, public EWLIB::CMsgQ
    {
    public:
        explicit CThreadBase( EWLIB::EW_THREAD_NAME_T      _strThreadName
                            , EWLIB::EW_THREAD_ID_T        _uiThreadID
                            , EWLIB::EC_THREAD_RUN_TYPE    _ecThreadRunType);

        explicit CThreadBase( EWLIB::EW_THREAD_NAME_T      _strThreadName
                            , EWLIB::EW_THREAD_ID_T        _uiThreadID
                            , EWLIB::EC_THREAD_RUN_TYPE    _ecThreadRunType
                            , EWLIB::EW_FUNCTION_T<void()> _function);

        virtual ~CThreadBase() = default;

    public:
        void AppSubcribe(CEWFW * _app);
        CEWFW & App();

    private:
        CEWFW * m_pEWFW;
        
    }; /* class CThreadBase */

} /* namespace EWFW */
#endif /* __EWFW_TASK_EW_THREAD_THREADBASE_H__ */