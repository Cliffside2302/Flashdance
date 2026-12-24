#pragma once


///////////////////////////////////////////////////////////////////////////////////////
// IDEA: Adds new, own, returns handles to all objects in the scene identified by UIDs.
// CPU Data in manager is kept separate from GPU data (meshes, buffers, etc)
///////////////////////////////////////////////////////////////////////////////////////

#include <vector>

#include <Physics\\Private\\RigidBody.h> //For Object WorldData
//#include <Renderer\\Private\\MeshClass> //For Mesh Data


struct Handle
{
	unsigned int index = 0;
	unsigned int generation = 0;
};


// Everything in the viewport and interactable will be a scene object
// Mesh and Rigid Body components are optional (nullptr)
// Not every object will have rigid body but every object needs location data -> maybe solve with inheritance and polymorphism?
// It should not be a deep tree of subclasses.
// The only class that inherits from this is the PlayerController since it holds a camera and extra methods
struct SceneObject
{
	public:
	void Initialize();
	void Destroy();
	void GetHandle();
	void GetVBufferView();
	void GetIBufferView();
	
	private:

	void* meshComponent = nullptr; 
	void* rigidBodyComponent = nullptr; //Handled by Physics and holds positional data
	void* vertexBufferViews = nullptr;//Passed to shaders after Buffer Uplaoded to GPU, managed by renderer

	bool requestDestroy = false;
	int uid = 0;
	bool initialized = false;

};

//Manages all the object in a scene
class SceneManager
{
	void Initialize();
	void EndFrame(); //Destroys all flagged objects and cleans up
	SceneObject* LookupHandle(Handle); //Returns the pointer to the Object from its handle

	std::vector<SceneObject> objectCollection = { };
	Handle objectHandles[100];
	std::vector<unsigned int> freeList;
};

