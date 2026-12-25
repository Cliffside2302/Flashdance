#pragma once


///////////////////////////////////////////////////////////////////////////////////////
// IDEA: Adds new, own, returns handles to all objects in the scene identified by UIDs.
// CPU Data in manager is kept separate from GPU data (meshes, buffers, etc)
///////////////////////////////////////////////////////////////////////////////////////

#include <vector>

#include <Physics\\Private\\RigidBody.h> //For Object WorldData
//#include <Renderer\\Private\\MeshClass> //For Mesh Data

template <typename Tag>
struct Handle { std::uint32_t index = 0, generation = 0; };

using MeshHandle = Handle<struct MeshTag>;
using RigidBodyHandle = Handle<struct BodyTag>;
using ObjectHandle = Handle<struct ObjectTag>;



// Everything in the viewport and interactable will be a scene object
// Mesh and Rigid Body components are optional (nullptr)
// Not every object will have rigid body but every object needs location data -> maybe solve with inheritance and polymorphism?
// It should not be a deep tree of subclasses.
// The only class that inherits from this is the PlayerController since it holds a camera and extra methods
struct SceneObject
{
	public:
	void Initialize();
	void GetHandle();
	void GetVBufferView();
	void GetIBufferView();
	
	bool requestDestroy = false;

	private:

	void* meshComponent = nullptr; 
	void* rigidBodyComponent = nullptr; //Handled by Physics and holds positional data
	void* vertexBufferViews = nullptr;//Passed to shaders after Buffer Uplaoded to GPU, managed by renderer

	int uid = 0;
	bool initialized = false;

};

//Manages all the object in a scene and owns them
class SceneManager
{
	public:
	void Initialize();
	ObjectHandle CreateObject(); //Creates a new Object and returns its handle
	void EndFrame(); //Destroys all flagged objects and cleans up
	SceneObject* LookupHandle(ObjectHandle handle); //Returns nullptr if the handle is stale
	void DestroyObject(ObjectHandle handle); //Flags an object as to be destroyed in EndFrame()

	private:
	std::vector<SceneObject> objectCollection = { }; //Stores the scene objects - index is the same as its handle in slots
	std::vector<ObjectHandle> handles = { }; //Store all handles to the scene Objects
	std::vector<unsigned int> freeSlots; //Stores the free slots of objectCollection and thus slots
};

