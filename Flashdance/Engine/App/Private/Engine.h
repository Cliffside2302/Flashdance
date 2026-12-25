#pragma once


#include <App\\Public\\IEngine.h>

//Render
#include <PlatformWin32\\Public\\IWindow.h>
#include <PlatformWin32\\Public\\WindowFactory.h>
#include <Renderer\\Public\\IRenderer.h>
#include <Renderer\\Public\\RenderFactory.h>

//Input
#include <Input\\Public\\IInputSink.h>
#include <Input\\Private\\InputManager.h>

//Misc
#include <Core\\Public\\Timer.h>
#include <App\\Private\\EngineContext.h> //For Callback CreateStruct

//Framework
#include <EngineFramework\\Private\\SceneManager.h>
#include <Physics\\Private\\PhysicsWorld.h>


//WIP - but is working as intended for now
#include <EngineFramework\\Private\\PlayerController.h>
#include <Renderer\\Private\\RenderData.h>
#include <Renderer\\Private\\D3D12MeshManager.h>
#include <Renderer\\Private\\D3D12ResourceManager.h>
#include <Renderer\\Private\\D3D12DeviceManager.h>




class Flashdance : public IEngine
{

public:
	virtual void Initialize(EngineCreateParams& params);
	virtual void Update();
	virtual void Shutdown();

private:
EngineContext currentContext = { };

private:
	//Working
	//Interfaces
	std::unique_ptr<IWindow> window = nullptr;
	std::unique_ptr<IRenderer> renderer = nullptr;

	//Concrete Types
	std::unique_ptr<InputManager> inputManager = nullptr; //Should be a singleton anyway
	std::unique_ptr<PhysicsWorld> physicsWorld = nullptr; //Singleton here aswell

	std::unique_ptr<Timer> engineTimer = nullptr;
	std::unique_ptr<Timer> frameTimer = nullptr;
	std::unique_ptr<Timer> physicsTimer = nullptr;



	//WIP
	std::unique_ptr<PlayerController> playerController = nullptr;
	std::unique_ptr<SceneManager> sceneManager = nullptr;
	//Graphics
	std::unique_ptr<D3D12DeviceManager> deviceManager = nullptr;
	std::unique_ptr<D3D12MeshManager> meshManager = nullptr;
	std::unique_ptr<D3D12ResourceManager> resourceManager = nullptr;

	void CreateDefaultScene();
};


