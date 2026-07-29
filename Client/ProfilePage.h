#pragma once
#include"Page.h"
#include"Model.h"
#include"Camera.h"
#include"Framebuffer.h"

class ProfilePage : public Page
{
public:
	ProfilePage(Lobby* lobby, int screenWidth, int screenHeight);

	void update(GLFWwindow* window, float time) override;

	void draw(Shader& render3d, Shader& render2d) override;
private:
	void createButtons();

	//preview
	std::vector<Model> models;
	Camera camera;
	Square preview;
	Framebuffer fbo;
	Model& getModel(std::string name);
	void createPreviewTexture(Shader& render3d);
	glm::vec2 getMouseInPreview(GLFWwindow* window);
	void moveCamera(GLFWwindow* window);

	//rotation handle
	glm::vec2 startRot;
	bool firstPress;

	//selection buttons
	bool selectGuns;
	bool selectBase;
	int scrollGun;
	int scrollBase;
	std::vector<Button> gunbuttons;
	std::vector<Button> basebuttons;
	void selectionScroll(GLFWwindow* window);
	void unlockGroup(std::vector<Button>& buttons, int group);
	void createSelectionButtons();
	


};