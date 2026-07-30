#pragma once
#include"Button.h"
#include"Client.h"

class PlayerButton
{
public:
	int id;
	Button button;

	PlayerButton() = default;
	PlayerButton(int id, Square square, std::function<void()> onClick);

	void sendPlayer(Network::Client& client);
};