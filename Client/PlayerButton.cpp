#include"PlayerButton.h"

PlayerButton::PlayerButton(int id, Square square, std::function<void()> onClick)
{
	this-> id = id;
	this->button = Button(square, onClick);

}

void PlayerButton::sendPlayer(Network::Client& client)
{
	Message output("select player");
	output.addSimple(id);

	client.addEvent(output, false);
}
