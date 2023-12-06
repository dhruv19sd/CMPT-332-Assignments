/* 
 * Group 10
 * Name: Vidhi Dhorajia, Dhruv Dalwadi 
 * NSID: ojk162, pzd905 
 * Student no:11331124, 11356773 
 * Course name: CMPT 332
 */

#include<stdio.h>
#include<monitor.h>
#include<stdbool.h>
#include<list.h>
#include<rtthreads.h>

#define cv_waitinglist 0
#define cv_signallist  1

/* Creatring lists*/
LIST **cv_list;
LIST *enterQ_list;
LIST *urgentQ_list;

enum procedure
{
	Enter,
	Leave,
	Wait,
	Signal
};

typedef struct messagetype
{
	enum procedure msg;
	int cv;
}MESSAGE; 

int s_thread;

static RttThreadId server_thread;


void RttMonInit(int numConds)
{

	int i;
	RttSchAttr schedAttr;

	schedAttr.startingtime = RTTZEROTIME;
	schedAttr.priority = RTTHIGH;
	schedAttr.deadline = RTTNODEADLINE;


	cv_list = (LIST**)malloc(sizeof(LIST*) * numConds);
	enterQ_list = ListCreate();
	urgentQ_list = ListCreate();
	
	for(i=0 ; i<numConds; i++)
	{
		cv_list[i] = ListCreate();
	}

	s_thread = RttCreate(&server_thread, (void(*)())(MonServer), 16000, "Creating Server thread", NULL, schedAttr, RTTUSR);

}

void RttMonEnter()
{
	MESSAGE message;
	u_int slen;
	slen = sizeof(message);

	message.msg = Enter;
	message.cv = 0;	

	RttSend(server_thread, &message, slen, NULL, NULL);

}

void RttMonLeave()
{
	MESSAGE message;
	u_int slen;
	slen = sizeof(message);

	message.msg = Leave;
	message.cv = 0;	

	RttSend(server_thread, &message, slen, NULL, NULL);
}

void RttMonWait(int cv)
{
	MESSAGE message;
	u_int slen;
	slen = sizeof(message);

	message.msg = Wait;
	message.cv = cv;	

	RttSend(server_thread, &message, slen, NULL, NULL);
}


void RttMonSignal(int cv)
{
	MESSAGE message;
	u_int slen;
	slen = sizeof(message);

	message.msg = Signal;
	message.cv = cv;	

	RttSend(server_thread, &message, slen, NULL, NULL);
}

void MonServer()
{
	u_int slen;
	char *reply;
	u_int rlen;
	MESSAGE *message;
	bool monitor_occupied = false;


	while(1)
	{
		RttThreadId *reply_thread_id;
		reply_thread_id = (RttThreadId*)malloc(sizeof(RttThreadId));
		
		message = (MESSAGE*)malloc(sizeof(MESSAGE));
		slen = sizeof(MESSAGE);

		RttReceive(reply_thread_id, message, &slen);

		reply = "Function Done";
		rlen = strlen(reply);

		switch (message->msg)
		{
			case Enter:
				if (monitor_occupied)
				{
						ListAppend(enterQ_list, reply_thread_id);
				}
				else
				{
						monitor_occupied = true;
						RttReply(*reply_thread_id, &reply, rlen);
				}
				break;
			case Leave:
				RttReply(*reply_thread_id, &reply, rlen);

				if (ListCount(urgentQ_list) > 0)
				{
						RttThreadId *t = (RttThreadId*)ListFirst(urgentQ_list);
						ListRemove(urgentQ_list);
						RttReply(*t, &reply, rlen);
				}
				else if (ListCount(enterQ_list) > 0)
				{
						RttThreadId *t = (RttThreadId*)ListFirst(enterQ_list);
						ListRemove(enterQ_list);
						RttReply(*t, &reply, rlen);
				}
				else
				{
						monitor_occupied = false;
				}
				break;
			case Wait:
				ListAppend(cv_list[message->cv], reply_thread_id);
				if (ListCount(urgentQ_list) > 0)
				{
						RttThreadId *t = (RttThreadId*)ListFirst(urgentQ_list);
						ListRemove(urgentQ_list);
						RttReply(*t, &reply, rlen);
				}
				else if (ListCount(enterQ_list) > 0)
				{
						RttThreadId *t = (RttThreadId*)ListFirst(enterQ_list);
						ListRemove(enterQ_list);
						RttReply(*t, &reply, rlen);
				}
				else
				{
						monitor_occupied = false;
				}
				break;
			case Signal:      
				if (ListCount(cv_list[message->cv]) > 0)
				{
						RttThreadId *t = ListFirst(cv_list[message->cv]);
						ListRemove(cv_list[message->cv]);

						ListAppend(urgentQ_list, reply_thread_id);
						RttReply(*t, &reply, rlen);
				}
				else
				{
						RttReply(*reply_thread_id, &reply, rlen);
				}
				break;
			default:
				printf("Error: Invalid message type\n");
				break;
		} 

	}
	
}


