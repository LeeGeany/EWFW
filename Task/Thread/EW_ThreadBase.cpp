/**
 * @file EW_ThreadBase.cpp
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-08-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#include "EW_ThreadBase.h"

#include "EWFW/CEWFW.h"

namespace EWFW
{

    CThreadBase::CThreadBase( EWLIB::EW_THREAD_NAME_T  _strThreadName
                        , EWLIB::EW_THREAD_ID_T        _uiThreadID
                        , EWLIB::EC_THREAD_RUN_TYPE    _ecThreadRunType)
    : CThread{ _strThreadName
             , _uiThreadID
             , _ecThreadRunType}
    , EWLIB::CMsgQ {static_cast<EWLIB::EW_MSGQ_KEY_T>(_uiThreadID)}
    , m_pEWFW{nullptr}
    {

    }

    CThreadBase::CThreadBase( EWLIB::EW_THREAD_NAME_T      _strThreadName
                            , EWLIB::EW_THREAD_ID_T        _uiThreadID
                            , EWLIB::EC_THREAD_RUN_TYPE    _ecThreadRunType
                            , EWLIB::EW_FUNCTION_T<void()> _function)
    : CThread{ _strThreadName
             , _uiThreadID
             , _ecThreadRunType
             , _function}
    , EWLIB::CMsgQ {static_cast<EWLIB::EW_MSGQ_KEY_T>(_uiThreadID)}
    , m_pEWFW{nullptr}
    {

    }

    void CThreadBase::AppSubcribe(CEWFW * _app)
    {
        m_pEWFW = _app;
    }

    CEWFW & CThreadBase::App()
    {
        return *m_pEWFW;
    }

} /* namespace EWFWW */