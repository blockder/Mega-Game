#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include<vector>
#include<string>
#include"Message.h"

namespace Network
{
	class Client
	{
	public:

		void Connect(std::string ip_port, int async);
		void Disconnect();
		bool isConnected();

		//read
		std::vector<Message> getRequests();

		//add
		void addUpdate(Message& message);
		void addEvent(Message& message, bool pin);

		//send
		void sendUpdates();
		void sendEvents();

		//ACK
		void returnACK(int messageId);
		void sendPinnedMessages();
		void unpin(int messageId, int reciever);
		bool isProcessed(int messageId);


	private:
		//connection
		SOCKET connection;
		addrinfo* serverAddress;

		//messages
		std::vector<MessageTo> updates;
		std::vector<MessageTo> events;
		const uint32_t maxMessageSize = 1000;
		std::vector<Message> combine(std::vector<MessageTo>& messages);

		//ACK
		int nextID;
		int resendTimer = 40;
		const size_t processedCapacity = 20;
		std::vector<MessageTo> ack;
		std::vector<int> processedMessages;
		void giveId(MessageTo& message, bool pin);

		void send(Message& message);
		bool getRequest(Message& message);
	};
}

