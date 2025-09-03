#ifndef _ClientReadPool_H
#define _ClientReadPool_H

#include <boost/unordered/unordered_map.hpp>
#include <boost/smart_ptr/shared_ptr.hpp>
#include <boost/unordered/unordered_map.hpp>
#include <boost/make_shared.hpp>

#define     MaxNetHandleQueueCount     256 
#define     MaxEventCount              1024 

#include   "client.h"
#ifndef EPOLLHANDLE
#define EPOLLHANDLE  int 
#endif 
struct ClientParamStruct
{
	read_callback    fnread;
	close_callback   fnclose;
	NETHANDLE        nClient;
	SOCKET           m_Socket;
	void*            pAddress;
};

class CClientReadPool
{
public:
	CClientReadPool(int nThreadCount);
   ~CClientReadPool();
   
   void                    destroyReadPool();
   EPOLLHANDLE                                  epfd[MaxNetHandleQueueCount];
   struct  epoll_event                          events[MaxNetHandleQueueCount][MaxEventCount];

   //≤Â»Î»ŒŒÒID 
   bool               InsertIntoTask(uint64_t nClientID);
   bool               DeleteFromTask(uint64_t nClientID);
   boost::atomic_bool bRunFlag;

private:
	int                   GetThreadOrder();
	int                   nGetCurrentThreadOrder;

	void ProcessFunc();
	static void* OnProcessThread(void* lpVoid);

	boost::atomic_uint64_t  nThreadProcessCount;
	std::mutex              threadLock;
    uint64_t                nTrueNetThreadPoolCount; 
	uint64_t                nGetCurClientID[MaxNetHandleQueueCount];
	boost::atomic_bool      bExitProcessThreadFlag[MaxNetHandleQueueCount];
	boost::atomic_bool      bCreateThreadFlag;
#ifdef  OS_System_Windows
    HANDLE                hProcessHandle[MaxNetHandleQueueCount];
#else
	pthread_t             hProcessHandle[MaxNetHandleQueueCount];
#endif

};

#endif