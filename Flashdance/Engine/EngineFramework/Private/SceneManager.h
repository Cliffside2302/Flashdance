#pragma once


///////////////////////////////////////////////////////////////////////////////////////
// IDEA: Adds new, own, returns handles to all objects in the scene identified by UIDs.
// CPU Data in manager is kept separate from GPU data (meshes, buffers, etc)
///////////////////////////////////////////////////////////////////////////////////////

#include <vector>

// Everything in the viewport and interactable will be a scene object
// Mesh and Rigid Body components are optional (nullptr)
// Not every object will have rigid body but every object needs location data -> maybe solve with inheritance and polymorphism?
// It should not be a deep tree of subclasses.
// The only class that inherits from this is the PlayerController since it holds a camera and extra methods
struct SceneObject
{
	void Initialize();
	void Destroy();
	void GetHandle();
	void GetVBufferView();
	void GetIBufferView();
	
	void* meshComponent = nullptr; //Uplaoded to GPU, managed by renderer
	void* rigidBodyComponent = nullptr; //Handled by Physics and holds positional data
	void* vertexBufferViews = nullptr;//Passed to shaders

	bool requestDestroy = false;
	int uid = 0;
	bool initialized = false;

};

//Manages all the object in a scene
class SceneManager
{
	void Initialize();
	void EndFrame(); //Destroys all flagged objects and cleans up



	std::vector<SceneObject> objectCollection = { };

};

