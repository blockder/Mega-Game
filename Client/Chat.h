#pragma once
#include"Text.h"
#include"Square.h"
#include"Client.h"
#include"TextField.h"


struct ChatMessage
{
	std::vector<Text> lines;
	int numLines;

	ChatMessage() = default;
	ChatMessage(std::string text, glm::vec3 center, float height, float maxWidth, int maxLineSize);

	void draw(Shader& render2d, float aspectRatio);
	void move(float right, float up);
};

class Tank;
class Chat
{
public:
	glm::vec3 center;
	float width;
	float height;
	std::vector<ChatMessage> messages;
	int maxLineSize;
	int maxLines;
	int totalLines;
	bool writeMode;

	Chat() = default;
	Chat(glm::vec3 center, float width, float height, int maxLines, int maxLineSize);

	void update(GLFWwindow* window, Network::Client& client, Tank& player);

	void draw(Shader& render2d, float apsectRatio);

	void addMessage(std::string message, std::string sender, glm::vec3 color);
	void addMessage(std::string message);
private:
	Square background;
	float lineHeight;
	Timer oldMsgTime;

	void adjustBackground();
	void deleteFirstMessage();

	//write
	TextField toSend;
	void write(GLFWwindow* window, Network::Client& client, Tank& player);

};