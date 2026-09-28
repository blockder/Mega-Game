#include"Chat.h"
#include"Tank.h"
#include"MyCompiler.h"
#include"Input.h"

Chat::Chat(glm::vec3 center, float width, float height, int maxLines, int maxLineSize)
{
	this->center = center;
	this->width = width;
	this->height = height;
	this->maxLineSize = maxLineSize;
	this->maxLines = maxLines;
	totalLines = 0;
	writeMode = false;
	lineHeight = height / maxLines;

	//background
	background = Square(center, width, height, "Textures/blank.png");
	background.setColor(glm::vec3(0));
	background.setOpacity(0.5);

	oldMsgTime = Timer(60);
	
	//write
	toSend = TextField(center + glm::vec3(width, -height - 0.1, 0), 2 * width, 0.05, 30, 10);

}


void Chat::update(GLFWwindow* window, Network::Client& client, Tank& player)
{
	write(window, client, player);
	

	//delete old messages
	if (!oldMsgTime.step())
	{
		deleteFirstMessage();
		oldMsgTime.reset();
	}
}

void Chat::draw(Shader& render2d, float aspectRatio)
{
	if (messages.size() > 0)
	{
		background.draw(render2d, aspectRatio);
	}

	for (ChatMessage& message : messages)
	{
		message.draw(render2d, aspectRatio);
	}
	
	//write mode
	if (writeMode)
	{
		toSend.draw(render2d, aspectRatio);
	}

}

void Chat::addMessage(std::string message, std::string sender, glm::vec3 color)
{
	addMessage(sender + ": " + message);
	messages.back().lines[0].setColor(color, 0);
}
void Chat::addMessage(std::string message)
{
	ChatMessage newMessage(message, center, lineHeight, width, maxLineSize);
	totalLines += newMessage.numLines;

	//move every message up
	for (ChatMessage& message : messages)
	{
		message.move(0, newMessage.numLines * lineHeight * 2);
	}

	//set new message pos
	newMessage.move(0, -height + (newMessage.numLines * 2 - 1) * lineHeight);

	//delete messages
	while (totalLines > maxLines)
	{
		deleteFirstMessage();
	}

	adjustBackground();
	oldMsgTime.reset();
	messages.push_back(newMessage);
}

void Chat::deleteFirstMessage()
{
	if (messages.size() == 0)
		return;

	totalLines -= messages[0].numLines;
	messages.erase(messages.begin());
	adjustBackground();
}
void Chat::adjustBackground()
{
	background.setScale(width, totalLines * lineHeight + 0.01);
	background.center.y = center.y - height + totalLines * lineHeight;
}

void Chat::write(GLFWwindow* window, Network::Client& client, Tank& player)
{
	if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS && !writeMode)
	{
		writeMode = true;
		player.base.locked = true;
	}

	//send message
	if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS && writeMode)
	{

		player.base.locked = false;
		writeMode = false;

		glm::vec3 color = glm::vec3(1, 0, 0);
		if (player.team == Packet::Team::blue)
			color = glm::vec3(0, 0, 1);

		//send to server
		Message output("chat");
		output.add(player.name);
		output.addSimple(color);
		output.add(toSend.input);
		client.addUpdate(output);

		toSend.clear();
	}

	//write mode
	if (writeMode)
	{
		toSend.update();
	}

}

//** ChatMessage **
ChatMessage::ChatMessage(std::string text, glm::vec3 center, float height, float maxWidth, int maxLineSize)
{
	
	std::vector<std::string> splitLines = MyCompiler::splitLine(text, " ", maxLineSize);
	for (int i = 0; i < splitLines.size(); i++)
	{
		Text line(splitLines[i], glm::vec3(0), height, maxWidth);
		line.setPos(glm::vec3(center.x - maxWidth + line.width, center.y - i * height * 2, center.z));
		lines.push_back(line);
	}
	this->numLines = splitLines.size();

}

void ChatMessage::draw(Shader& render2d, float aspectRatio)
{
	for (Text& line : lines)
	{
		line.draw(render2d, aspectRatio);
	}

}

void ChatMessage::move(float right, float up)
{
	for (Text& line: lines)
	{
		line.setPos(glm::vec3(line.center.x + right, line.center.y + up, 0));
	}

}
