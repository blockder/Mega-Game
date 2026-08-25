#pragma once
#include"Page.h"
#include"Model.h"
#include"Camera.h"
#include"Framebuffer.h"
#include"ButtonGroup.h"

class ProfilePage : public Page
{
public:
	ProfilePage(Lobby* lobby, int screenWidth, int screenHeight);

	void update(GLFWwindow* window, float time) override;

	void draw(Shader& render3d, Shader& render2d) override;
private:
	void createButtons();
	//lock groups
	ButtonGroup selection;
	ButtonGroup gunSel;
	ButtonGroup baseSel;
	ButtonGroup colorSel;

	//preview
	std::deque<Model> models;
	Camera camera;
	Square preview;
	Framebuffer fbo;
	Model* base;
	Model* gun;
	Model& getModel(std::string name);
	void createPreviewTexture(Shader& render3d);
	glm::vec2 getMouseInPreview(GLFWwindow* window);
	void moveCamera(GLFWwindow* window);

	//rotation handle
	glm::vec2 startRot;
	bool firstPress;

	//selection buttons
	int select;
	int scrollGun;
	int scrollBase;
	int scrollColor;
	void selectionScroll(GLFWwindow* window);
	void createSelectionButtons();
	void createColorButton(glm::vec3 color);
	void createBaseButton(std::string modelName, const char* texture);
	void createGunButton(std::string modelName, const char* texture);

	


};