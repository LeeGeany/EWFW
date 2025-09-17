/**
 * @file EW_TCPServerBase.cpp
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-09-11
 * 
 * @copyright Copyright (c) 2025
 * 
 */

 #include  "EW_TCPServerBase.h"

namespace EWFW
{
    CTCPServerBase::CTCPServerBase( EWLIB::EW_SERVER_NAME_T _strThreadName
                                  , EWLIB::EW_THREAD_ID_T   _uiThreadID
                                  , EWLIB::EW_PORT_T        _usLocalPort)
    : CThread {_strThreadName, _uiThreadID, EWLIB::EC_THREAD_RUN_TYPE::THREAD_LOOP_T}
    , CTCPServer {_usLocalPort}
    {

    }

    void CTCPServerBase::PreOperate()
    {
        // Step.1 | Server Socket Open
        Socket();

        // Step.2 |  Adjust Listeningg socket to non-blocking
        uint16_t flags = fcntl(m_sockServer, F_GETFL, 0);
        fcntl(m_sockServer, F_SETFL, flags | O_NONBLOCK);

        // Step.3 |  Make reuse socket if disconnet client
        SetSockOption(EWLIB::EC_SOCKET_OPT::EW_REUSEADDR);

        // Step.4 |  Set Server Info / Port
        setServerInfo();

        // Step.5 |  Bind Socket
        Bind();

        // Step.6 |  Listen Client
        Listen();

        // Step.7 |  create epoll
        m_iEpoll = epoll_create1(0);
        if(m_iEpoll < 0) {
            std::cout << "[ERROR] : Errno | " << errno << "\n";
        }

        //subscribe server socket into epoll
        m_stEpollEvent.events       = EPOLLIN;
        m_stEpollEvent.data.fd      = m_sockServer;
        epoll_ctl(m_iEpoll, EPOLL_CTL_ADD, m_sockServer, &m_stEpollEvent);
    };

    void CTCPServerBase::Operate()
    {

        /* return value ret is represented how many event in epoll queue */
        int n = epoll_wait(m_iEpoll, &m_arrEpollEvent[0], EWLIB::EW_EPOLL_MAX_SIZE, -1);
        if(n < 0) {

            std::cout << "[ERROR] : Errno | " << errno << "\n";
        
        } else if (n == 0) {

            std::cout << "[TIMEOUT] : Time out!\n";

        } else {

            for(int i = 0; i < n; ++i)
            {
                // 새로운 연결 수락
                if (m_arrEpollEvent[i].data.fd == m_sockServer) {

                    EWLIB::EW_SOCKET_T          tSockClient{0};
                    EWLIB::EW_SOCKET_ADDR_IN_T  tClientInfo{0,};
                    EWLIB::EW_SOCKET_LENGTH_T   tSocketLenth{0};

                    tSockClient = accept(  m_sockServer
                                        , (EWLIB::EW_SOCKET_ADDR_T*)(&tClientInfo)
                                        , (EWLIB::EW_SOCKET_LENGTH_T*)(&tSocketLenth));

                    if(tSockClient < 0) {

                        std::cout << "[ERROR] : Errno | " << errno << "\n";

                    } else {

                        // 클라이언트 소켓도 non-blocking으로
                        uint16_t flags = fcntl(tSockClient, F_GETFL, 0);
                        fcntl(tSockClient, F_SETFL, flags | O_NONBLOCK);

                        // Socket option no delay. Because send data size must be under 1460byte
                        // MTU size is 1500byte. So Ethernet Protocol connection occupy 40byte for header
                        // This is much faster. Also use splice(), sendfile() as well.
                        int32_t option = 1;
                        SetSockOption(tSockClient, EWLIB::EC_SOCKET_OPT::EW_TCP_NODELAY, &option);

                        // epoll에 등록 (읽기 + 쓰기 가능 상태 감지)
                        m_stEpollEvent.events = EPOLLIN;        // Edge-triggered
                        m_stEpollEvent.data.fd = tSockClient;
                        epoll_ctl(m_iEpoll, EPOLL_CTL_ADD, tSockClient, &m_stEpollEvent);

                    }

                } else {

                    EWLIB::EW_SOCKET_T tSockClient = m_arrEpollEvent[i].data.fd;

                    // 클라이언트 소켓에서 데이터 수신
                    if (m_arrEpollEvent[i].events & EPOLLIN) {
                        
                        char tpRecvBuffer[EWLIB::EW_PACKET_SIZE] = "";
                        ssize_t count = recv(tSockClient, &tpRecvBuffer[0], EWLIB::EW_PACKET_SIZE, 0);
                        
                        if (count <= 0) {

                            std::cout << "[ALERT] | Client disconnected: " << tSockClient << "\n";
                            Close(tSockClient);
                            // unordered map erase
                            size_t tSize = m_umSockClient.size();
                            for(int iter = 0; iter < tSize; ++iter)
                            {

                            }
                            epoll_ctl(m_iEpoll, EPOLL_CTL_DEL, tSockClient, nullptr);

                        } else {
                            
                            // isAssemble??
                            if(false) {
                                // Put Ring Buffer
                            } else {
                                // Make a Packet
                                // put into receieve
                                OnReceive(&tpRecvBuffer[0], count);
                            }
                        }

                    } else if(m_arrEpollEvent[i].events & EPOLLOUT) {

                        EWLIB::EW_SOCKET_T client_fd = m_arrEpollEvent[i].data.fd;

                        auto & queue = m_umSendDataBuffer[client_fd];

                        while(!queue.empty()) 
                        {
                            ST_TCP_PACKET_T & buf = queue.front();
                            ssize_t sent = send(client_fd, &(buf.data.data()[0]), EW_PACKET_SIZE, 0);

                            if (sent == -1) {
                                if (errno == EAGAIN || errno == EWOULDBLOCK) {

                                    std::cout << "[ALERT] Client disconnected: " << client_fd << "\n";

                                    struct epoll_event ev;
                                    ev.events =  EPOLLOUT;
                                    ev.data.fd = client_fd;
                                    epoll_ctl(m_iEpoll, EPOLL_CTL_MOD, client_fd, &ev);
                                
                                } else {

                                    std::cout << "[ALERT] Client disconnected: " << client_fd << "\n";

                                    close(client_fd);
                                    m_umSendDataBuffer.erase(client_fd);


                                    epoll_ctl(m_iEpoll, EPOLL_CTL_DEL, client_fd, nullptr);
                                }
                            }

                            queue.pop_front();

                        }

                        // 다 보낸 경우 EPOLLOUT 제거
                        struct epoll_event ev;
                        ev.events = EPOLLIN | EPOLLET;
                        ev.data.fd = client_fd;
                        epoll_ctl(m_iEpoll, EPOLL_CTL_MOD, client_fd, &ev);

                } else {

                    /* Do Nothing */
                    
                }
            }
        }
        }

     
    }

    void CTCPServer::PostOperate()
    {

        for (auto iter : m_umClientSocket) {
            close(iter.second);
        }

        close(m_iListenSocket);

    }

} /* namespace EWLIB */