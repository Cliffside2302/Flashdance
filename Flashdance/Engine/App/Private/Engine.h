#pragma once


#include <App\\Public\\IEngine.h>

//Render
#include <Window\\Public\\IWindow.h>
#include <Window\\Private\\WindowFactory.h>
#include <Graphics\\Public\\IGraphicsBackend.h>
#include <Graphics\\Public\\RenderFactory.h>

//Input
#include <Input\\Public\\IInputSink.h>
#include <Input\\Private\\InputManager.h>

//Misc
#include <Core\\Private\\Timer.h>
#include <Core\\Public\\Vertex.h>

//Framework
#include <Core\\Public\\RenderData.h>
#include <EngineFramework\\Private\\SceneManager.h>
#include <Physics\\Private\\PhysicsWorld.h>
#include <Window\\Public\\IWindowListener.h>

//Refine
#include <EngineFramework\\Private\\PlayerController.h>


class Flashdance : public IEngine, public IWindowListener
{
	public: //IEngine methods
	virtual void Initialize(EngineCreateParams& params) override;
	virtual void Update() override;
	virtual void Shutdown() override;

	public: //IWindowListener methods
	virtual void OnResize(unsigned int nexX, unsigned int newY) override;
	virtual void OnCreate() override;
	virtual void OnMinimized() override;

	private:

	std::vector<MeshHandle> meshes = { };

	private:
	//Interfaces
	std::unique_ptr<IWindow> window = nullptr;
	std::unique_ptr<IGraphicsBackend> graphics = nullptr;

	//Concrete Types
	std::unique_ptr<InputManager> inputManager = nullptr; //Should be a singleton anyway
	std::unique_ptr<PhysicsWorld> physicsWorld = nullptr; //Singleton here aswell

	std::unique_ptr<Timer> engineTimer = nullptr;
	std::unique_ptr<Timer> frameTimer = nullptr;
	std::unique_ptr<Timer> physicsTimer = nullptr;

	std::unique_ptr<PlayerController> playerController = nullptr;
	std::unique_ptr<SceneManager> sceneManager = nullptr;

	void CreateDefaultScene();
	void UpdateWindowTitle();
	void EvaluateActionQueue();
};


